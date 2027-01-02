//! Choosing a file without holding up the window: the answer comes later, in `look`. macOS sometimes has no picker for us
//! (+[NSOpenPanel openPanel] gives nothing back), and rfd ends the program then. In that case its own osascript shows one.
use crate::App;
use eframe::egui::Context;
use std::future::Future;
use std::path::{Path, PathBuf};
use std::sync::mpsc::{channel, Receiver, TryRecvError};
use std::sync::Arc;
use std::task::{Poll, Wake, Waker};

pub struct Pick {
    answer: Receiver<Option<PathBuf>>,
    then: Box<dyn FnOnce(&mut App, &Path)>,
}

struct Unpark(std::thread::Thread);
impl Wake for Unpark {
    fn wake(self: Arc<Self>) {
        self.0.unpark();
    }
}
fn wait<T>(mut f: std::pin::Pin<Box<dyn Future<Output = T> + Send>>) -> T {
    let waker = Waker::from(Arc::new(Unpark(std::thread::current())));
    loop {
        if let Poll::Ready(v) = f.as_mut().poll(&mut std::task::Context::from_waker(&waker)) {
            return v;
        }
        std::thread::park();
    }
}

/// the picker opens here, on the main thread (macOS insists); a thread waits for the answer
fn start(app: &mut App, ctx: &Context, f: impl Future<Output = Option<rfd::FileHandle>> + Send + 'static, then: impl FnOnce(&mut App, &Path) + 'static) {
    let (tx, answer) = channel();
    let (f, ctx) = (Box::pin(f), ctx.clone());
    std::thread::spawn(move || {
        let _ = tx.send(wait(f).map(|h| h.path().to_path_buf()));
        ctx.request_repaint();
    });
    app.pick = Some(Pick { answer, then: Box::new(then) });
}
pub fn open(app: &mut App, ctx: &Context, what: &str, ext: &[&str], then: impl FnOnce(&mut App, &Path) + 'static) {
    if app.pick.is_some() {
        return;
    }
    #[cfg(target_os = "macos")]
    if !mac::has(c"NSOpenPanel", objc2::sel!(openPanel)) {
        return start(app, ctx, async { mac::ask("choose file", "") }, then);
    }
    start(app, ctx, rfd::AsyncFileDialog::new().add_filter(what, ext).pick_file(), then);
}
pub fn save(app: &mut App, ctx: &Context, what: &str, ext: &[&str], name: &str, then: impl FnOnce(&mut App, &Path) + 'static) {
    if app.pick.is_some() {
        return;
    }
    #[cfg(target_os = "macos")]
    if !mac::has(c"NSSavePanel", objc2::sel!(savePanel)) {
        let name = name.to_owned();
        return start(app, ctx, async move { mac::ask("choose file name default name (item 1 of argv)", &name) }, then);
    }
    start(app, ctx, rfd::AsyncFileDialog::new().add_filter(what, ext).set_file_name(name).save_file(), then);
}

#[cfg(target_os = "macos")]
mod mac {
    use objc2::{msg_send, rc::Retained, runtime::{AnyClass, AnyObject, Sel}};

    /// does macOS give us a picker? (main thread)
    pub fn has(class: &std::ffi::CStr, sel: Sel) -> bool {
        #[cfg(debug_assertions)]
        if std::env::var("CLOCKWISE_TEST_PICK").is_ok_and(|h| h == "none") {
            return false;
        }
        let Some(c) = AnyClass::get(class) else { return false };
        // SAFETY: both class methods take nothing and give back an object, or nil
        let p: Option<Retained<AnyObject>> = unsafe { msg_send![c, performSelector: sel] };
        p.is_some()
    }
    /// a program of Apple's shows it instead; the name goes along as an argument, never as part of the script
    pub fn ask(how: &str, name: &str) -> Option<rfd::FileHandle> {
        let out = std::process::Command::new("/usr/bin/osascript")
            .args(["-e", "on run argv", "-e", "activate", "-e", &format!("return POSIX path of ({how})"), "-e", "end run", name])
            .output()
            .ok()?;
        let path = String::from_utf8(out.stdout).ok()?;
        let path = path.strip_suffix('\n').unwrap_or(&path);
        (out.status.success() && !path.is_empty()).then(|| std::path::PathBuf::from(path).into())
    }
}

/// every time the window is drawn
pub fn look(app: &mut App) {
    let Some(p) = app.pick.take() else { return };
    match p.answer.try_recv() {
        Ok(Some(path)) => (p.then)(app, &path),
        Ok(None) | Err(TryRecvError::Disconnected) => {}
        Err(TryRecvError::Empty) => app.pick = Some(p),
    }
}

/// CLOCKWISE_TEST_PICK=new, =none as if macOS had none, or =old for how it was: the picker by itself after three seconds (.github/workflows/mac-freeze.yml)
#[cfg(debug_assertions)]
pub fn test(app: &mut App, ctx: &Context) {
    use std::sync::atomic::{AtomicU32, Ordering};
    static N: AtomicU32 = AtomicU32::new(0);
    let Ok(how) = std::env::var("CLOCKWISE_TEST_PICK") else { return };
    ctx.request_repaint_after(std::time::Duration::from_millis(50));
    if ctx.input(|i| i.time) > 3.0 && N.fetch_add(1, Ordering::Relaxed) == 0 {
        eprintln!("picker: {how}");
        if how == "old" {
            rfd::FileDialog::new().pick_file();
        } else {
            open(app, ctx, "Clockwise mods", &["zip", "lua"], |_, _| {});
        }
    }
}
