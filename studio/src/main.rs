//! Clockwise's settings window and character creator.
#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

mod ai;
mod art;
mod creator;
mod mods;
mod net;
mod pages;
mod pick;
#[cfg(debug_assertions)]
mod shots;
mod theme;

use eframe::egui::{self, pos2, vec2, Align2, Color32, FontId, RichText, Sense, Stroke, TextureHandle, TextureOptions};
use serde_json::Value;
use std::collections::HashMap;
use std::time::{Duration, Instant};

#[derive(Clone, Copy, PartialEq)]
pub enum Tab {
    Friends,
    Perms,
    Ai,
    General,
    Play,
    Physics,
    Gallery,
    Creator,
    Mods,
    Updates,
    Credits,
    Persona,
}

const TABS: [(Tab, &str); 11] = [
    (Tab::Friends, "Friends"),
    (Tab::Perms, "Permissions"),
    (Tab::Ai, "Pet AI"),
    (Tab::General, "General"),
    (Tab::Play, "Gun and rope"),
    (Tab::Physics, "Physics"),
    (Tab::Gallery, "My characters"),
    (Tab::Creator, "Character creator"),
    (Tab::Mods, "Mods"),
    (Tab::Updates, "Updates"),
    (Tab::Credits, "Credits"),
];

pub struct App {
    pub link: net::Link,
    /// the engine's last answer to "state"
    pub state: Value,
    /// how often we have been called to the front (the menu bar or tray icon); None until the first answer
    front: Option<i64>,
    pub tab: Tab,
    pub faces: HashMap<i64, TextureHandle>,
    faces_for: String,
    pub stamp: u64,
    toast: Option<(String, Instant)>,
    pub creator: creator::Creator,
    pub ai: ai::Ai,
    pub mods: mods::Mods,
    was_focused: bool,
    /// the slot just saved, lit up in the gallery
    pub fresh_slot: Option<usize>,
    pub delete_armed: Option<(usize, Instant)>,
    /// the character whose file we asked for, to save it somewhere (and not to edit it)
    pub export: Option<(usize, String)>,
    importing: Option<usize>,
    pub pick: Option<pick::Pick>,
    #[cfg(debug_assertions)]
    shots: Option<shots::Shots>,
}

impl App {
    pub fn id(&self, name: &str) -> i64 {
        self.state["ids"][name].as_i64().unwrap_or(-1)
    }

    pub fn cmd(&self, id: i64, who: i64) {
        self.link.send(format!("cmd {id} {who}"));
    }

    pub fn toast(&mut self, text: impl Into<String>) {
        self.toast = Some((text.into(), Instant::now()));
    }

    pub fn friends(&self) -> Vec<Value> {
        self.state["friends"].as_array().cloned().unwrap_or_default()
    }

    pub fn show(&mut self, tab: Tab) {
        self.tab = tab;
        self.link.send("state");
    }

    fn answers(&mut self, ctx: &egui::Context) {
        while let Some((req, answer)) = self.link.next() {
            let v = match answer {
                Ok(v) => v,
                Err(_) => {
                    self.toast("Clockwise is not answering. Is it still running?");
                    continue;
                }
            };
            if let Some(e) = v["error"].as_str() {
                let e = e.to_owned();
                self.creator.saving = None;
                self.importing = None;
                self.toast(e);
            } else if req == "faces" {
                self.take_faces(ctx, &v);
            } else if let Some(n) = req.strip_prefix("tut ") {
                self.ai.take_slide(ctx, n.parse().unwrap_or(0), &v);
            } else if req.starts_with("get ") {
                let data = art::unb64(v["data"].as_str().unwrap_or(""));
                if let Some((_, name)) = self.export.take_if(|(slot, _)| req[4..].parse() == Ok(*slot)) {
                    self.save_file(ctx, &name, data);
                    continue;
                }
                match art::Creature::open(&data) {
                    Some(mut c) => {
                        c.slot = req[4..].parse().ok();
                        self.creator.load(c);
                        self.tab = Tab::Creator;
                    }
                    None => self.toast("Could not open that character for editing."),
                }
            } else {
                let front = v["front"].as_i64();
                if self.front.is_some() && front > self.front {
                    ctx.send_viewport_cmd(egui::ViewportCommand::Minimized(false));
                    ctx.send_viewport_cmd(egui::ViewportCommand::Focus);
                }
                self.front = front;
                if let Some(id) = v["goto"].as_str().and_then(|g| g.strip_prefix("modlog:")) {
                    self.tab = Tab::Mods;
                    self.mods.log = Some(id.to_owned());
                }
                if let Some(t) = ai::tab_named(v["goto"].as_str().unwrap_or("")) {
                    self.tab = t;
                    self.ai.tut = None;
                }
                self.state = v;
                if req.starts_with("save ") {
                    self.saved();
                    self.imported();
                } else if req.starts_with("delete ") {
                    self.stamp += 1;
                }
                self.want_faces();
            }
        }
    }

    fn saved(&mut self) {
        let Some(slot) = self.creator.saving.take() else { return };
        self.stamp += 1;
        let me = self.friends().into_iter().find(|f| f["slot"] == slot);
        if let Some(f) = me {
            if f["out"] != 1 {
                self.cmd(self.id("bring") + f["who"].as_i64().unwrap_or(0), -1);
            }
        }
        let name = self.creator.c.name.clone();
        self.toast(format!("{name} is saved and on screen."));
        self.creator = Default::default();
        self.fresh_slot = Some(slot);
        self.tab = Tab::Gallery;
    }

    /// a .clockchar file is the character exactly as Clockwise keeps it
    fn save_file(&mut self, ctx: &egui::Context, name: &str, data: Vec<u8>) {
        let clean: String = name.chars().filter(|c| !c.is_control() && !"\\/:*?\"<>|".contains(*c)).collect();
        let clean = clean.trim_matches(['.', ' ']);
        let file = format!("{}.clockchar", if clean.is_empty() { "character" } else { clean });
        let name = name.to_owned();
        pick::save(self, ctx, "Clockwise characters", &["clockchar"], &file, move |app, path| {
            let mut path = path.to_path_buf();
            if path.extension().is_none() {
                path.set_extension("clockchar");
            }
            let done = std::fs::write(&path, data).is_ok();
            app.toast(if done { format!("{name} is exported.") } else { "Could not write that file.".to_owned() });
        });
    }

    pub fn import(&mut self, path: &std::path::Path) {
        const MAX: u64 = 6 * 1024 * 1024;
        let data = std::fs::metadata(path).ok().filter(|m| m.is_file() && m.len() <= MAX).and_then(|_| std::fs::read(path).ok());
        let Some(data) = data else { return self.toast("That is not a Clockwise character.") };
        let slot = self.state["slots"].as_array().and_then(|s| s.iter().position(|v| *v == 0));
        let Some(slot) = slot else { return self.toast("All your character spots are full. Delete one first.") };
        self.importing = Some(slot);
        self.link.send(format!("save {slot}\n{}", art::b64(&data)));
    }

    fn imported(&mut self) {
        let Some(slot) = self.importing.take() else { return };
        self.stamp += 1;
        self.fresh_slot = Some(slot);
        self.tab = Tab::Gallery;
        if let Some(f) = self.friends().into_iter().find(|f| f["slot"] == slot) {
            if f["out"] != 1 {
                self.cmd(self.id("bring") + f["who"].as_i64().unwrap_or(0), -1);
            }
            self.toast(format!("{} is here!", f["name"].as_str().unwrap_or("")));
        }
    }

    /// everyone's picture, asked for again only when someone new turns up
    fn want_faces(&mut self) {
        let mut key = self.stamp.to_string();
        for f in self.friends() {
            key += &format!("|{}{}", f["who"], f["name"]);
        }
        if key != self.faces_for {
            self.faces_for = key;
            self.link.send("faces");
        }
    }

    fn take_faces(&mut self, ctx: &egui::Context, v: &Value) {
        let (w, h) = (v["w"].as_u64().unwrap_or(0) as usize, v["h"].as_u64().unwrap_or(0) as usize);
        self.faces.clear();
        for (who, data) in v["faces"].as_object().into_iter().flatten() {
            let px = art::unb64(data.as_str().unwrap_or(""));
            if let (Ok(who), true) = (who.parse(), px.len() == w * h * 4 && w > 0) {
                let img = egui::ColorImage::from_rgba_unmultiplied([w, h], &px);
                self.faces.insert(who, ctx.load_texture("face", img, TextureOptions::LINEAR));
            }
        }
    }

    pub fn face(&self, ui: &mut egui::Ui, who: i64, size: egui::Vec2) {
        let (rect, _) = ui.allocate_exact_size(size, Sense::hover());
        self.paint_face(ui.painter(), who, rect);
    }

    pub fn paint_face(&self, painter: &egui::Painter, who: i64, rect: egui::Rect) {
        if let Some(t) = self.faces.get(&who) {
            painter.image(t.id(), rect, egui::Rect::from_min_max(pos2(0., 0.), pos2(1., 1.)), Color32::WHITE);
        }
    }

    fn nav(&mut self, ui: &mut egui::Ui) {
        ui.add_space(4.0);
        ui.horizontal(|ui| {
            ui.add_space(10.0);
            ui.label(RichText::new("Clockwise").size(15.0).strong().color(theme::INK));
        });
        ui.add_space(12.0);
        ui.spacing_mut().item_spacing.y = 2.0;
        for (tab, name) in TABS {
            if tab == Tab::Perms && !self.state["mac"].is_object() {
                continue; // only macOS has them
            }
            let (rect, resp) = ui.allocate_exact_size(vec2(ui.available_width(), 34.0), Sense::click());
            let on = self.tab == tab;
            if on || resp.hovered() {
                ui.painter().rect_filled(rect, 8.0, if on { theme::RAISED } else { theme::CARD });
            }
            let color = if on || resp.hovered() { theme::INK } else { theme::DIM };
            icon(ui.painter(), tab, egui::Rect::from_center_size(pos2(rect.left() + 19.0, rect.center().y), vec2(16.0, 16.0)), color);
            ui.painter().text(pos2(rect.left() + 38.0, rect.center().y), Align2::LEFT_CENTER, name, FontId::proportional(13.5), color);
            if (tab == Tab::Perms && mods::needs(&self.state) != (false, false)) || (tab == Tab::Mods && mods::broken(&self.state)) {
                let at = pos2(rect.right() - 18.0, rect.center().y);
                ui.painter().circle_filled(at, 8.0, Color32::from_rgb(0xff, 0x4d, 0x4d));
                ui.painter().text(at, Align2::CENTER_CENTER, "!", FontId::proportional(12.0), Color32::WHITE);
            }
            if tab == Tab::Updates && matches!(self.state["up"]["st"].as_i64(), Some(3 | 6)) {
                ui.painter().circle_filled(pos2(rect.right() - 16.0, rect.center().y), 4.5, theme::LIVE);
            }
            if resp.clicked() {
                self.ai.tut = None;
                self.fresh_slot = None;
                self.show(tab);
            }
        }
    }

    fn draw_toast(&mut self, ctx: &egui::Context) {
        let Some((text, at)) = &self.toast else { return };
        let left = Duration::from_millis(3500).saturating_sub(at.elapsed());
        if left.is_zero() {
            self.toast = None;
            return;
        }
        egui::Area::new(egui::Id::unique("toast"))
            .anchor(Align2::CENTER_BOTTOM, vec2(100.0, -18.0))
            .order(egui::Order::Foreground)
            .show(ctx, |ui| {
                egui::Frame::new().fill(theme::STRONG).corner_radius(9).inner_margin(egui::Margin::symmetric(16, 9)).show(ui, |ui| {
                    ui.set_max_width(520.0);
                    ui.label(RichText::new(text).color(theme::ON_STRONG));
                });
            });
        ctx.request_repaint_after(left);
    }
}

/// the sidebar's little line drawings
fn icon(p: &egui::Painter, tab: Tab, r: egui::Rect, color: Color32) {
    let s = Stroke::new(1.5, color);
    let at = |x: f32, y: f32| pos2(r.left() + x * r.width() / 24.0, r.top() + y * r.height() / 24.0);
    let line = |a: (f32, f32), b: (f32, f32)| {
        p.line_segment([at(a.0, a.1), at(b.0, b.1)], s);
    };
    let ring = |x: f32, y: f32, rad: f32| {
        p.circle_stroke(at(x, y), rad * r.width() / 24.0, s);
    };
    match tab {
        Tab::Friends => {
            ring(9., 8., 4.);
            line((3., 20.), (6., 15.));
            line((6., 15.), (12., 15.));
            line((12., 15.), (15., 20.));
            ring(18., 9., 2.5);
            line((17., 15.), (21., 19.));
        }
        Tab::Ai => {
            for (a, b) in [((4., 5.), (20., 5.)), ((20., 5.), (20., 17.)), ((20., 17.), (12., 17.)), ((12., 17.), (7., 21.)), ((7., 21.), (7., 17.)), ((7., 17.), (4., 17.)), ((4., 17.), (4., 5.))] {
                line(a, b);
            }
            line((12., 8.), (12., 14.));
            line((9., 11.), (15., 11.));
        }
        Tab::Perms => {
            for (a, b) in [((12., 3.), (20., 6.)), ((20., 6.), (19., 14.)), ((19., 14.), (12., 21.)), ((12., 21.), (5., 14.)), ((5., 14.), (4., 6.)), ((4., 6.), (12., 3.))] {
                line(a, b);
            }
            line((9., 12.), (11., 14.));
            line((11., 14.), (15., 10.));
        }
        Tab::Mods => {
            for (a, b) in [((4., 8.), (9., 8.)), ((15., 8.), (20., 8.)), ((20., 8.), (20., 20.)), ((20., 20.), (4., 20.)), ((4., 20.), (4., 8.))] {
                line(a, b);
            }
            ring(12., 7., 3.);
        }
        Tab::Updates => {
            let mut last = (19.5, 9.);
            for i in 1..=14 {
                let a = -0.4 - i as f32 * 0.38;
                let next = (12. + 8. * a.cos(), 12. + 8. * a.sin());
                line(last, next);
                last = next;
            }
            line((20., 3.), (20., 9.));
            line((20., 9.), (14., 9.));
        }
        Tab::Credits => {
            for (a, b) in [((12., 20.), (4., 11.)), ((4., 11.), (4.5, 7.)), ((4.5, 7.), (8., 5.)), ((8., 5.), (12., 8.)), ((12., 8.), (16., 5.)), ((16., 5.), (19.5, 7.)), ((19.5, 7.), (20., 11.)), ((20., 11.), (12., 20.))] {
                line(a, b);
            }
        }
        Tab::General => {
            line((3., 7.), (13., 7.));
            ring(16., 7., 2.5);
            line((11., 17.), (21., 17.));
            ring(8., 17., 2.5);
        }
        Tab::Play => {
            ring(12., 12., 7.);
            line((12., 2.), (12., 8.));
            line((12., 16.), (12., 22.));
            line((2., 12.), (8., 12.));
            line((16., 12.), (22., 12.));
        }
        Tab::Physics => {
            line((12., 3.), (12., 15.));
            line((7., 10.), (12., 15.));
            line((17., 10.), (12., 15.));
            line((5., 21.), (19., 21.));
        }
        Tab::Gallery => {
            for (x, y) in [(3., 3.), (14., 3.), (3., 14.), (14., 14.)] {
                p.rect_stroke(egui::Rect::from_min_max(at(x, y), at(x + 7., y + 7.)), 1.0, s, egui::StrokeKind::Middle);
            }
        }
        Tab::Persona => {}          // (not in the menu at the side)
        Tab::Creator => {
            line((4., 20.), (5., 15.));
            line((5., 15.), (16., 4.));
            line((16., 4.), (20., 8.));
            line((20., 8.), (9., 19.));
            line((9., 19.), (4., 20.));
        }
    }
}

impl eframe::App for App {
    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame) {
        let ctx = ui.ctx().clone();
        self.answers(&ctx);
        pick::look(self);
        #[cfg(debug_assertions)]
        pick::test(self, &ctx);
        let focused = ctx.input(|i| i.focused);
        if focused && !self.was_focused {
            self.link.send("upfocus");         // coming back to the window looks for a new version
        }
        self.was_focused = focused;
        let dropped = ctx.input(|i| i.raw.dropped_files.first().map(|f| f.path().to_path_buf()));
        if let Some(path) = dropped.clone().filter(|p| p.extension().is_some_and(|e| e.eq_ignore_ascii_case("lua") || e.eq_ignore_ascii_case("zip"))) {
            mods::import(self, &path);
        }
        if let Some(path) = dropped.filter(|p| p.extension().is_some_and(|e| e.eq_ignore_ascii_case("clockchar"))) {
            self.import(&path);
        }
        #[cfg(debug_assertions)]
        if let Some(mut s) = self.shots.take() {
            s.step(self, &ctx);
            self.shots = Some(s);
        }
        if let (Some(n), false) = (self.ai.tut, self.state.is_null()) {
            egui::CentralPanel::default()
                .frame(egui::Frame::new().fill(egui::Color32::from_rgb(0x10, 0x13, 0x12)).inner_margin(egui::Margin::symmetric(28, 22)))
                .show(ui, |ui| ai::tutorial(self, ui, n));
            return;
        }
        egui::Panel::left("nav")
            .exact_size(208.0)
            .resizable(false)
            .frame(egui::Frame::new().fill(theme::SIDE).inner_margin(egui::Margin::symmetric(12, 14)))
            .show(ui, |ui| self.nav(ui));
        egui::CentralPanel::default()
            .frame(egui::Frame::new().fill(theme::BG).inner_margin(egui::Margin { left: 26, right: 26, top: 22, bottom: 18 }))
            .show(ui, |ui| {
                if self.state.is_null() {
                    ui.label(theme::dim("Connecting..."));
                } else if self.tab == Tab::Creator {
                    creator::page(self, ui);
                } else {
                    egui::ScrollArea::vertical()
                        .id_salt(self.tab as u8)
                        .auto_shrink([false, false])
                        .scroll_bar_visibility(egui::scroll_area::ScrollBarVisibility::AlwaysHidden)
                        .show(ui, |ui| pages::page(self, ui));
                }
            });
        self.draw_toast(&ctx);
    }
}

fn main() -> eframe::Result {
    let url = std::env::var("CLOCKWISE_URL").unwrap_or_default();
    let viewport = egui::ViewportBuilder::default()
        .with_title("Clockwise Settings")
        .with_app_id("clockwise-studio")
        .with_inner_size([1180.0, 840.0])
        .with_min_inner_size([860.0, 600.0]);
    let viewport = match eframe::icon_data::from_png_bytes(include_bytes!("../../res/clockwise.png")) {
        Ok(icon) => viewport.with_icon(icon),
        Err(_) => viewport,
    };
    #[allow(unused_mut)]
    let mut options = eframe::NativeOptions { viewport, centered: true, ..Default::default() };
    // The bundle is a menu bar app, and this window would inherit that: ask to be an ordinary app, so it is in Cmd+Tab and the Dock.
    #[cfg(target_os = "macos")]
    {
        use winit::platform::macos::{ActivationPolicy, EventLoopBuilderExtMacOS};
        options.event_loop_builder = Some(Box::new(|b| {
            b.with_activation_policy(ActivationPolicy::Regular);
        }));
    }
    eframe::run_native(
        "Clockwise",
        options,
        Box::new(move |cc| {
            theme::apply(&cc.egui_ctx);
            let link = net::Link::start(&url, cc.egui_ctx.clone()).ok_or("open this window from Clockwise's menu")?;
            link.send("state");
            Ok(Box::new(App {
                link,
                state: Value::Null,
                front: None,
                tab: Tab::Friends,
                faces: HashMap::new(),
                faces_for: String::new(),
                stamp: 0,
                toast: None,
                creator: Default::default(),
                ai: Default::default(),
                mods: Default::default(),
                was_focused: false,
                fresh_slot: None,
                delete_armed: None,
                export: None,
                importing: None,
                pick: None,
                #[cfg(debug_assertions)]
                shots: shots::Shots::from_env(),
            }))
        }),
    )
}
