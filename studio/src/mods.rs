//! The Mods page, and on a Mac the Permissions page.
use crate::pages::{heading, num, text};
use crate::theme::{self, dim, primary, section, switch};
use crate::App;
use eframe::egui::{self, vec2, Align, Color32, Layout, RichText, Ui};
use serde_json::Value;
use std::collections::HashMap;
use std::time::{Duration, Instant};

#[derive(Default)]
pub struct Mods {
    /// numbers and texts being changed: not overwritten by the engine's answers meanwhile
    edit: HashMap<String, String>,
    slide: HashMap<String, f64>,
    armed: Option<(String, Instant)>,
    /// whose log is open ("" = everybody's)
    pub log: Option<String>,
}

/// a mod is broken: the menu shows a dot
pub fn broken(state: &Value) -> bool {
    state["mods"].as_array().into_iter().flatten().any(|m| num(&m["on"]) == 1 && !text(&m["err"]).is_empty())
}

pub fn import(app: &mut App, path: &std::path::Path) {
    let name = path.file_name().map(|n| n.to_string_lossy().into_owned()).unwrap_or_default();
    let most = if name.to_ascii_lowercase().ends_with(".zip") { 32 } else { 1 };
    match std::fs::read(path) {
        Ok(d) if d.len() < most * 1_000_000 => {
            app.link.send(format!("modadd\n{name}\n{}", crate::art::b64(&d)));
            app.tab = crate::Tab::Mods;
        }
        Ok(d) => app.toast(format!("That file is {:.1} MB. A mod may have {most} MB at most.", d.len() as f64 / 1e6)),
        Err(_) => app.toast("Could not read that file."),
    }
}

fn boxed(ui: &mut Ui, inside: impl FnOnce(&mut Ui)) {
    theme::card().show(ui, |ui| {
        ui.set_width(ui.available_width());
        inside(ui);
    });
}

/// a row: a name with a line of explanation, and something on the right
fn row(ui: &mut Ui, name: &str, about: &str, right: impl FnOnce(&mut Ui)) {
    ui.horizontal(|ui| {
        ui.set_min_height(38.0);
        ui.with_layout(Layout::right_to_left(Align::Center), |ui| {
            right(ui);
            ui.with_layout(Layout::top_down(Align::Min), |ui| {
                ui.spacing_mut().item_spacing.y = 1.0;
                ui.label(name);
                if !about.is_empty() {
                    ui.add(egui::Label::new(RichText::new(about).color(theme::DIM).size(12.0)).wrap());
                }
            });
        });
    });
}

fn option(app: &mut App, ui: &mut Ui, id: &str, o: &Value) {
    let (key, name) = (text(&o["id"]), text(&o["name"]));
    let set = |app: &App, v: String| app.link.send(format!("modset\n{id}\n{key}\n{v}"));
    let slot = format!("{id}\n{key}");
    row(ui, name, text(&o["about"]), |ui| match text(&o["kind"]) {
        "switch" => {
            let on = o["value"] == true;
            if switch(ui, on).clicked() {
                set(app, if on { "0" } else { "1" }.into());
            }
        }
        "choice" => {
            let now = text(&o["value"]).to_owned();
            egui::ComboBox::from_id_salt(&slot).selected_text(&now).show_ui(ui, |ui| {
                for c in o["choices"].as_array().into_iter().flatten() {
                    if ui.selectable_label(text(c) == now, text(c)).clicked() {
                        set(app, text(c).into());
                    }
                }
            });
        }
        "number" => {
            let mut v = app.mods.slide.get(&slot).copied().or(o["value"].as_f64()).unwrap_or(0.0);
            let r = ui.add(egui::Slider::new(&mut v, o["min"].as_f64().unwrap_or(0.0)..=o["max"].as_f64().unwrap_or(100.0)).step_by(o["step"].as_f64().unwrap_or(1.0)));
            if r.changed() {
                app.mods.slide.insert(slot.clone(), v);
            }
            if app.mods.slide.contains_key(&slot) && !r.dragged() && !r.has_focus() {
                app.mods.slide.remove(&slot);
                set(app, format!("{v}"));
            }
        }
        _ => {
            let had = text(&o["value"]).to_owned();
            let v = app.mods.edit.entry(slot.clone()).or_insert_with(|| had.clone());
            let r = ui.add(egui::TextEdit::singleline(v).desired_width(200.0));
            let v = v.clone();
            if !r.has_focus() {
                app.mods.edit.remove(&slot);
                if r.lost_focus() && v != had {
                    set(app, v);
                }
            }
        }
    });
}

fn mod_name(state: &Value, id: &str) -> String {
    state["mods"].as_array().into_iter().flatten().find(|m| text(&m["id"]) == id).map_or(id, |m| text(&m["name"])).to_owned()
}

/// the log as text, the oldest first, for the clipboard
fn plain(lines: &[Value]) -> String {
    let mut o = String::new();
    for l in lines {
        o += &format!("{} {}: ", text(&l["at"]), text(&l["m"]));
        if !text(&l["fn"]).is_empty() {
            o += &format!("{} failed: ", text(&l["fn"]));
        }
        o += text(&l["t"]);
        if num(&l["n"]) > 1 {
            o += &format!(" ({} times)", num(&l["n"]));
        }
        if !text(&l["trace"]).is_empty() {
            o += "\n";
            o += text(&l["trace"]);
        }
        o += "\n";
    }
    o
}

fn log_page(app: &mut App, ui: &mut Ui, who: String) {
    let red = Color32::from_rgb(0xff, 0x8a, 0x8a);
    let all = app.state["modlog"].as_array().cloned().unwrap_or_default();
    let mut ids: Vec<String> = app.state["mods"].as_array().into_iter().flatten().map(|m| text(&m["id"]).to_owned()).collect();
    for l in &all {
        if !ids.iter().any(|i| i == text(&l["m"])) {
            ids.push(text(&l["m"]).to_owned());
        }
    }
    let lines: Vec<Value> = all.into_iter().filter(|l| who.is_empty() || text(&l["m"]) == who).collect();
    let title = if who.is_empty() { "Mod logs".to_owned() } else { format!("Log of {}", mod_name(&app.state, &who)) };
    heading(ui, &title, |ui| {
        if primary(ui, "Back").clicked() {
            app.mods.log = None;
        }
    });
    ui.add(egui::Label::new(dim("What the mods print and everything that went wrong, the newest first. It starts empty each time Clockwise starts.")).wrap());
    ui.add_space(4.0);
    ui.horizontal(|ui| {
        let mut now = who.clone();
        let shown = if who.is_empty() { "All mods".to_owned() } else { mod_name(&app.state, &who) };
        egui::ComboBox::from_id_salt("whose log").selected_text(shown).show_ui(ui, |ui| {
            ui.selectable_value(&mut now, String::new(), "All mods");
            for i in &ids {
                ui.selectable_value(&mut now, i.clone(), mod_name(&app.state, i));
            }
        });
        if now != who {
            app.mods.log = Some(now);
        }
        if !lines.is_empty() {
            if ui.button("Copy").clicked() {
                ui.ctx().copy_text(plain(&lines));
                app.toast("Copied the log.");
            }
            if ui.button("Clear").clicked() {
                app.link.send(format!("modunlog\n{who}"));
            }
        }
    });
    ui.add_space(6.0);
    boxed(ui, |ui| {
        if lines.is_empty() {
            ui.label(dim("Nothing here yet."));
        }
        for (i, l) in lines.iter().rev().enumerate() {
            if i > 0 {
                ui.separator();
            }
            let mut top = text(&l["at"]).to_owned();
            if who.is_empty() {
                top += &format!("  {}", mod_name(&app.state, text(&l["m"])));
            }
            if num(&l["n"]) > 1 {
                top += &format!("  {} times", num(&l["n"]));
            }
            ui.label(RichText::new(top).size(11.5).color(theme::DIM));
            if !text(&l["fn"]).is_empty() {
                ui.add(egui::Label::new(RichText::new(format!("{} failed", text(&l["fn"]))).strong().color(red)).wrap());
            }
            let t = RichText::new(text(&l["t"])).monospace().size(12.5);
            ui.add(egui::Label::new(if num(&l["e"]) == 1 { t.color(red) } else { t }).wrap());
            if !text(&l["trace"]).is_empty() {
                ui.add(egui::Label::new(RichText::new(text(&l["trace"])).monospace().size(11.0).color(theme::DIM)).wrap());
            }
        }
    });
}

pub fn page(app: &mut App, ui: &mut Ui) {
    if let Some(who) = app.mods.log.clone() {
        return log_page(app, ui, who);
    }
    heading(ui, "Mods", |ui| {
        if ui.button("How to make one").clicked() {
            app.link.send("modhelp");
        }
        if ui.button("Mod logs").on_hover_text("What all mods print, and what went wrong").clicked() {
            app.mods.log = Some(String::new());
        }
        if ui.button("Copy AI prompt").on_hover_text("A text for ChatGPT, Claude or another AI, so that it can make a mod for you").clicked() {
            ui.ctx().copy_text(text(&app.state["modprompt"]).to_owned());
            app.toast("Copied. Paste it into your AI and write what mod you want at the end.");
        }
        if ui.button("Open folder").clicked() {
            app.link.send("modfolder");
        }
        if primary(ui, "Add a mod").clicked() {
            if let Some(path) = rfd::FileDialog::new().add_filter("Clockwise mods", &["zip", "lua"]).pick_file() {
                import(app, &path);
            }
        }
    });
    ui.add(egui::Label::new(dim("A mod is a .zip, a folder or a small .lua file that teaches your friends something new. Copy AI prompt gives you a text for ChatGPT, Claude or another AI, so that it can make one for you. Mods can do anything with the pets and nothing with your computer: no files, no internet, no clicking or typing.")).wrap());
    ui.add_space(6.0);
    let mods = app.state["mods"].as_array().cloned().unwrap_or_default();
    if mods.is_empty() {
        boxed(ui, |ui| {
            ui.label(RichText::new("No mods yet").strong());
            ui.add(egui::Label::new(dim("Try one of the examples below, drop a .zip or .lua file on this window, or put it in the mods folder. It starts right away.")).wrap());
        });
    }
    if app.mods.armed.as_ref().is_some_and(|(_, at)| at.elapsed() > Duration::from_secs(4)) {
        app.mods.armed = None;
    }
    for m in &mods {
        let (id, on, err) = (text(&m["id"]).to_owned(), num(&m["on"]) == 1, text(&m["err"]));
        ui.push_id(&id, |ui| boxed(ui, |ui| {
            let name = [text(&m["name"]), text(&m["version"])].join(" ");
            let by = if text(&m["author"]).is_empty() { String::new() } else { format!("by {}", text(&m["author"])) };
            let twin = mods.iter().any(|o| o["id"] != m["id"] && o["name"] == m["name"]);
            let file = if twin { format!("({})", text(&m["file"])) } else { String::new() };
            let about = [text(&m["about"]), &by, &file].join(" ");
            row(ui, name.trim(), about.trim(), |ui| {
                if switch(ui, on).clicked() {
                    app.link.send(format!("modtog\n{id}"));
                }
            });
            if on && !err.is_empty() {
                ui.add(egui::Label::new(RichText::new(err).color(Color32::from_rgb(0xff, 0x8a, 0x8a))).wrap());
            }
            let (opts, fold) = (m["opts"].as_array().map_or(0, Vec::len), num(&m["fold"]) == 1);
            if on && !m["keys"].is_null() {
                row(ui, "Read the whole keyboard", "For games with more keys than the arrows, WASD and space. It then sees every key you press, also in other apps and in passwords. Only for mods you trust.", |ui| {
                    if switch(ui, num(&m["keys"]) == 1).clicked() {
                        app.link.send(format!("modkeys\n{id}"));
                    }
                });
            }
            if on && !fold {
                for o in m["opts"].as_array().into_iter().flatten() {
                    option(app, ui, &id, o);
                }
            }
            ui.horizontal(|ui| {
                if on && opts > 0 && ui.button(if fold { format!("Show options ({opts})") } else { "Hide options".to_owned() }).clicked() {
                    app.link.send(format!("modfold\n{id}"));
                }
                ui.with_layout(Layout::right_to_left(Align::Center), |ui| {
                let armed = app.mods.armed.as_ref().is_some_and(|(a, _)| *a == id);
                if ui.button(if armed { "Sure?" } else { "Delete" }).clicked() {
                    if armed {
                        app.mods.armed = None;
                        app.link.send(format!("moddel\n{id}"));
                    } else {
                        app.mods.armed = Some((id.clone(), Instant::now()));
                        let file = text(&m["file"]);
                        app.toast(if num(&m["dir"]) == 1 { format!("Press again to delete the folder {file}. It moves to mods/deleted.") } else { format!("Press again to delete the file {file} for good.") });
                    }
                }
                if ui.button("Log").clicked() {
                    app.mods.log = Some(id.clone());
                }
                });
            });
        }));
        ui.add_space(8.0);
    }
    let examples: Vec<(usize, Value)> = app.state["modex"].as_array().into_iter().flatten().cloned().enumerate().filter(|(_, x)| num(&x["have"]) == 0).collect();
    if !examples.is_empty() {
        section(ui, "Examples");
        boxed(ui, |ui| {
            for (i, x) in &examples {
                row(ui, text(&x["name"]), text(&x["about"]), |ui| {
                    if ui.button("Add").clicked() {
                        app.link.send(format!("modex {i}"));
                    }
                });
            }
        });
    }
}

/// what is switched on but cannot work without a permission
pub fn needs(state: &Value) -> (bool, bool) {
    let (m, sw) = (&state["mac"], num(&state["ai"]["sw"]));
    (m.is_object() && num(&m["ax"]) == 0 && (num(&state["winmove"]) == 1 || sw & 12 != 0), m.is_object() && num(&m["rec"]) == 0 && sw & 2050 != 0)
}

pub fn permissions(app: &mut App, ui: &mut Ui) {
    heading(ui, "Permissions", |ui| {
        if ui.button("Check again").clicked() {
            app.link.send("state");
        }
    });
    ui.add(egui::Label::new(dim("macOS asks before a program may do these things. Everything else works without them.")).wrap());
    ui.add_space(6.0);
    let m = app.state["mac"].clone();
    let (ax, rec) = needs(&app.state);
    let note = num(&m["note"]);
    boxed(ui, |ui| {
        for (id, name, about, ok, need, button) in [
            ("ax", "Accessibility", "So they can push, pull and climb your windows, and read, press and type if you switch that on in Pet AI.", num(&m["ax"]) == 1, ax, "Open settings"),
            ("rec", "Screen Recording", "Called Screen and System Audio Recording on newer Macs. For the names of your windows and for \"Pets can look at the screen\" in Pet AI. Nothing is recorded or saved.", num(&m["rec"]) == 1, rec, "Open settings"),
            ("note", "Notifications", "To hear about new versions, and when a mod fails.", note == 1, false, if note == 2 { "Open settings" } else { "Allow" }),
        ] {
            let title = if need { format!("{name}  -  needed") } else { name.to_owned() };
            row(ui, &title, about, |ui| {
                if ok {
                    ui.label(RichText::new("Allowed").strong().color(theme::LIVE));
                } else if (if need { primary(ui, button) } else { ui.button(button) }).clicked() {
                    app.link.send(format!("perm {id}"));
                }
            });
            ui.add_space(4.0);
        }
    });
    section(ui, "How");
    boxed(ui, |ui| {
        for t in [
            "1.  Press Open settings and switch Clockwise on in the list.",
            "2.  Come back here: it says Allowed after a few seconds. If macOS offers to quit and open Clockwise again, you can press Later.",
            "3.  It is on but still not allowed here? Take Clockwise out of the list with the minus button and press Open settings again.",
            "4.  Clockwise is not in the list? Press the plus button there and pick it in Applications.",
        ] {
            ui.add(egui::Label::new(dim(t)).wrap());
        }
    });
    ui.allocate_space(vec2(1.0, 4.0));
}
