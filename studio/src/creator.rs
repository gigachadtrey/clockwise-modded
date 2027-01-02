//! The character creator: 1. Parts, 2. Pose, 3. Lines. Sized to fit the window without scrolling.
use crate::art::{self, Creature, DRAW, GROUND, H, ORDER, PART, W};
use crate::theme::{self, choice, dim, primary, segmented};
use crate::App;
use eframe::egui::{self, pos2, vec2, Align, Color32, Layout, Pos2, Rect, RichText, Sense, Stroke, TextureHandle, TextureOptions, Ui};
use image::RgbaImage;

const CAT_GROUPS: [(&str, &[&str]); 5] = [
    ("Alone", &["idle", "zzz", "morning", "night", "hop", "stare", "doing"]),
    ("Handled", &["click", "pet", "drag", "thrown", "land", "getup", "wake"]),
    ("Friends", &["hi", "bye", "wave", "hug", "hugback", "comfort", "knock"]),
    ("Play", &["window", "ride", "tag", "catch", "tagend"]),
    ("Gun", &["shot", "scared", "mourn", "revive", "patch"]),
];

/// what a kind of line is called, and when it is said
fn cat_info(k: &str) -> (&'static str, &'static str) {
    match k {
        "idle" => ("Doing nothing", "now and then, while just standing around"),
        "click" => ("Poked", "when you click them"),
        "drag" => ("Being dragged", "while you drag them"),
        "thrown" => ("Thrown", "as they fly through the air"),
        "land" => ("Hard landing", "after a rough landing"),
        "getup" => ("Getting up", "as they stand back up"),
        "wake" => ("Woken up", "when you wake them"),
        "pet" => ("Petted", "when you pet them"),
        "wave" => ("Waving", "when they wave"),
        "hi" => ("Arriving", "when they show up"),
        "bye" => ("Leaving", "when you send them away"),
        "zzz" => ("Sleeping", "while asleep"),
        "window" => ("Sitting on a window", "while sitting on a window"),
        "ride" => ("Riding a moving window", "while the window they are on moves"),
        "stare" => ("Stared at", "when your cursor lingers on them"),
        "hop" => ("Jumping", "when they jump"),
        "morning" => ("In the morning", "as a greeting before noon"),
        "night" => ("Late at night", "when it is late"),
        "comfort" => ("Comforting a friend", "to a friend who had a bad fall"),
        "tag" => ("Tagging someone", "as they tag someone"),
        "catch" => ("Catching someone", "when they catch someone"),
        "tagend" => ("End of tag", "when the game is over"),
        "knock" => ("Bumped into", "when someone bumps into them"),
        "hug" => ("Hugging", "when they hug a friend"),
        "hugback" => ("Hugging back", "when a friend hugs them"),
        "shot" => ("Shot", "when they get shot"),
        "scared" => ("Scared of the gun", "when they see the gun"),
        "mourn" => ("A friend is down", "when a friend goes down"),
        "revive" => ("Revived", "when they are brought back"),
        "patch" => ("Patched up", "after being patched up"),
        "doing" => ("Doing their action", "during their special action"),
        _ => ("Other", "sometimes"),
    }
}

#[derive(Clone, Copy)]
enum Drag {
    Joint(usize),
    Part { i: usize, from: Pos2, at: [f32; 2], joint: [f32; 2] },
}

pub struct Creator {
    pub c: Creature,
    step: usize,
    cat: String,
    one_picture: bool,
    cropping: usize,
    sel: usize,
    sheet: Option<RgbaImage>,
    sheet_tex: Option<TextureHandle>,
    loop_points: Vec<[f32; 2]>,
    drag: Option<Drag>,
    rig_tex: Option<TextureHandle>,
    preview_tex: Option<TextureHandle>,
    /// each part on its own canvas; emptied whenever something moves
    canvases: Vec<RgbaImage>,
    focus_box: bool,
    /// the slot being saved, until the engine answers
    pub saving: Option<usize>,
}

impl Default for Creator {
    fn default() -> Self {
        Creator {
            c: Default::default(),
            step: 0,
            cat: "idle".into(),
            one_picture: true,
            cropping: 1,
            sel: 1,
            sheet: None,
            sheet_tex: None,
            loop_points: Vec::new(),
            drag: None,
            rig_tex: None,
            preview_tex: None,
            canvases: Vec::new(),
            focus_box: false,
            saving: None,
        }
    }
}

impl Creator {
    pub fn load(&mut self, c: Creature) {
        *self = Creator { c, one_picture: false, ..Default::default() };
    }

    fn changed(&mut self) {
        self.canvases.clear();
        self.rig_tex = None;
    }

    fn set_sheet(&mut self, img: RgbaImage) {
        self.sheet = Some(img);
        self.sheet_tex = None;
        self.loop_points.clear();
    }

    /// a picture from a file or the clipboard: the whole character, or the next part
    fn take_picture(&mut self, img: RgbaImage, part: Option<usize>) -> bool {
        if let Some(i) = part.or_else(|| (!self.one_picture).then(|| self.c.next_empty_part().unwrap_or(self.sel))) {
            if !self.c.load_part(i, &img) {
                return false;
            }
            self.sel = i;
            self.changed();
        } else {
            self.set_sheet(img);
        }
        true
    }

    #[cfg(debug_assertions)]
    pub fn demo(&mut self, step: usize, sheet: Option<RgbaImage>) {
        self.step = step;
        if let Some(s) = sheet {
            self.set_sheet(s);
        }
        self.changed();
    }
}

fn clipboard() -> Option<RgbaImage> {
    let mut cb = arboard::Clipboard::new().ok()?;
    // a copied file: its picture, not its icon
    if let Ok(files) = cb.get().file_list() {
        return files.first().and_then(|f| std::fs::read(f).ok()).and_then(|d| art::decode(&d));
    }
    let i = cb.get_image().ok()?;
    RgbaImage::from_raw(i.width as u32, i.height as u32, i.bytes.into_owned()).map(art::shrink)
}

fn pick_file(app: &mut App, ctx: &egui::Context, part: Option<usize>) {
    crate::pick::open(app, ctx, "Pictures", &["png", "jpg", "jpeg", "gif", "webp", "bmp"], move |app, path| picked(app, path, part));
}

fn picked(app: &mut App, path: &std::path::Path, part: Option<usize>) {
    let ok = std::fs::read(path).ok().and_then(|d| art::decode(&d)).is_some_and(|img| app.creator.take_picture(img, part));
    if !ok {
        app.toast("Could not read that picture.");
    }
}

fn paste(app: &mut App) {
    match clipboard() {
        Some(img) => {
            if !app.creator.take_picture(img, None) {
                app.toast("That picture is empty.");
            }
        }
        None => app.toast("There is no picture on the clipboard."),
    }
}

fn texture(ui: &Ui, name: &str, img: &RgbaImage) -> TextureHandle {
    let color = egui::ColorImage::from_rgba_unmultiplied([img.width() as usize, img.height() as usize], img.as_raw());
    ui.ctx().load_texture(name, color, TextureOptions::LINEAR)
}

fn full_uv() -> Rect {
    Rect::from_min_max(pos2(0., 0.), pos2(1., 1.))
}

/// the see-through checkerboard
fn checker(painter: &egui::Painter, rect: Rect) {
    painter.rect_filled(rect, 8.0, theme::BG);
    let p = painter.with_clip_rect(rect.shrink(2.0));
    let cell = 9.0;
    for y in 0..(rect.height() / cell).ceil() as i32 {
        for x in 0..(rect.width() / cell).ceil() as i32 {
            if (x + y) % 2 == 0 {
                let at = rect.min + vec2(x as f32, y as f32) * cell;
                p.rect_filled(Rect::from_min_size(at, vec2(cell, cell)), 0.0, Color32::from_white_alpha(9));
            }
        }
    }
}

pub fn page(app: &mut App, ui: &mut Ui) {
    let mine = app.friends().iter().filter(|f| f["slot"].as_i64().unwrap_or(-1) >= 0).count();
    let v_key = |i: &egui::InputState| {
        i.events.iter().any(|e| matches!(e, egui::Event::Key { key: egui::Key::V, pressed: false, modifiers, .. } if modifiers.command))
    };
    if app.creator.step == 0 && !ui.ctx().egui_wants_keyboard_input() && ui.input(v_key) {
        paste(app);
    }

    ui.horizontal(|ui| {
        let title = if app.creator.c.slot.is_some() { format!("Editing {}", app.creator.c.name) } else { "Character creator".into() };
        ui.label(RichText::new(title).heading().strong().color(theme::INK));
        ui.with_layout(Layout::right_to_left(Align::Center), |ui| {
            if (app.creator.c.slot.is_some() || !app.creator.c.name.is_empty()) && mine < 8 && ui.button("+ New").clicked() {
                app.creator = Default::default();
            }
        });
    });
    if let Some(i) = segmented(ui, &["1. Parts", "2. Pose", "3. Lines"], app.creator.step) {
        app.creator.step = i;
        app.creator.focus_box = i == 2;
    }
    ui.add_space(2.0);

    let body_height = ui.available_height() - 38.0;
    ui.allocate_ui(vec2(ui.available_width(), body_height), |ui| {
        ui.set_min_size(vec2(ui.available_width(), body_height));
        match app.creator.step {
            0 => parts_step(app, ui),
            1 => pose_step(app, ui),
            _ => lines_step(app, ui),
        }
    });

    ui.horizontal(|ui| {
        ui.label(dim(format!("{} spots left", 8usize.saturating_sub(mine))));
        ui.with_layout(Layout::right_to_left(Align::Center), |ui| {
            let editing = app.creator.c.slot.is_some();
            let step = app.creator.step;
            if step == 2 || editing {
                let label = if editing { "Save changes" } else { "Save and bring them out" };
                if primary(ui, label).clicked() {
                    save(app);
                }
            }
            let mut go = None;
            if step < 2 {
                let clicked = if editing { ui.button("Next").clicked() } else { primary(ui, "Next").clicked() };
                if clicked {
                    go = Some(step + 1);
                }
            }
            if step > 0 && ui.button("Back").clicked() {
                go = Some(step - 1);
            }
            if let Some(s) = go {
                app.creator.step = s;
                app.creator.focus_box = s == 2;
            }
        });
    });
}

fn cats(app: &App) -> Vec<String> {
    app.state["cats"].as_array().into_iter().flatten().filter_map(|v| v.as_str().map(str::to_owned)).collect()
}

fn full(c: &Creature, k: &str) -> bool {
    c.lines.get(k).is_some_and(|t| !art::split(t).is_empty())
}

fn save(app: &mut App) {
    if app.creator.saving.is_some() {
        return;
    }
    let c = &app.creator.c;
    if c.name.trim().is_empty() {
        return app.toast("Give your character a name.");
    }
    // arms and legs are optional
    let missing: Vec<String> = (0..2).filter(|&i| c.parts[i].is_none()).map(|i| PART[i].to_lowercase()).collect();
    if !missing.is_empty() {
        return app.toast(format!("Still needs: {}.", missing.join(", ")));
    }
    let cats = cats(app);
    let gaps: Vec<&str> = cats.iter().filter(|k| !full(c, k) && !(k.as_str() == "doing" && c.action == 0)).map(|k| cat_info(k).0).collect();
    if !gaps.is_empty() {
        return app.toast(format!("Every kind of line is required. Still empty: {}", gaps.join(", ")));
    }
    let free = app.state["slots"].as_array().and_then(|s| s.iter().position(|v| v.as_i64() == Some(0)));
    let Some(slot) = c.slot.or(free) else { return app.toast("All your character spots are full. Delete one first.") };
    let req = format!("save {slot}\n{}", art::b64(&c.file(&cats)));
    app.creator.saving = Some(slot);
    app.link.send(req);
}

/// the narrow column on the left, and the board that takes the rest
fn split_stage<T>(ui: &mut Ui, state: &mut T, side: impl FnOnce(&mut T, &mut Ui), board: impl FnOnce(&mut T, &mut Ui, Rect)) {
    let area = ui.available_rect_before_wrap();
    let left = Rect::from_min_size(area.min, vec2(230.0, area.height()));
    let right = Rect::from_min_max(pos2(left.right() + 12.0, area.top()), area.max);
    ui.scope_builder(egui::UiBuilder::new().max_rect(left), |ui| {
        ui.set_clip_rect(left.expand(2.0));
        side(state, ui);
    });
    ui.painter().rect_filled(right, 12.0, theme::CARD);
    ui.scope_builder(egui::UiBuilder::new().max_rect(right.shrink(10.0)), |ui| board(state, ui, right.shrink(10.0)));
}

fn center_note(ui: &Ui, rect: Rect, text: &str) {
    ui.painter().text(rect.center(), egui::Align2::CENTER_CENTER, text, egui::FontId::proportional(13.0), theme::DIM);
}

fn parts_step(app: &mut App, ui: &mut Ui) {
    let actions = app.state["actions"].as_array().cloned().unwrap_or_default();
    let mut want_file: Option<Option<usize>> = None;
    let mut want_paste = false;
    let mut nothing = false;
    let mut state = (&mut *app, &mut want_file);
    split_stage(
        ui,
        &mut state,
        |(app, want_file), ui| {
            let cr = &mut app.creator;
            ui.add(egui::TextEdit::singleline(&mut cr.c.name).hint_text("Name").char_limit(24).desired_width(f32::INFINITY).margin(vec2(10.0, 8.0)));
            ui.label(dim("Special action"));
            let name_of = |id: i64| actions.iter().find(|a| a["id"].as_i64() == Some(id)).and_then(|a| a["name"].as_str()).unwrap_or("").to_owned();
            egui::ComboBox::from_id_salt("action").width(ui.available_width()).selected_text(name_of(cr.c.action)).show_ui(ui, |ui| {
                for a in &actions {
                    let id = a["id"].as_i64().unwrap_or(0);
                    ui.selectable_value(&mut cr.c.action, id, name_of(id));
                }
            });
            ui.horizontal(|ui| {
                ui.label(dim("Size"));
                ui.spacing_mut().slider_width = 110.0;
                ui.add(egui::Slider::new(&mut cr.c.size, 50..=200).step_by(5.0).suffix("%"));
            });
            ui.label(dim("Body parts from"));
            if let Some(i) = segmented(ui, &["One picture", "One per part"], usize::from(!cr.one_picture)) {
                cr.one_picture = i == 0;
            }
            if ui.button("Paste from clipboard").clicked() {
                want_paste = true;
            }
            if cr.one_picture {
                if ui.button("Choose a picture...").clicked() {
                    **want_file = Some(None);
                }
                if let Some(mut sheet) = cr.sheet.take() {
                    if ui.button("Remove plain background").clicked() {
                        nothing = !art::clear_background(&mut sheet);
                        cr.sheet_tex = None;
                    }
                    cr.sheet = Some(sheet);
                    ui.label(dim("Pick a part, then drag a loop around it."));
                    egui::Grid::new("chips").num_columns(2).spacing(vec2(5.0, 5.0)).show(ui, |ui| {
                        for (n, i) in ORDER.into_iter().enumerate() {
                            let tick = if cr.c.parts[i].is_some() { "✔ " } else { "" };
                            if choice(ui, cr.cropping == i, &format!("{tick}{}", PART[i])).clicked() {
                                cr.cropping = i;
                                cr.sel = i;
                            }
                            if n % 2 == 1 {
                                ui.end_row();
                            }
                        }
                    });
                }
            }
        },
        |(app, want_file), ui, rect| {
            if !app.creator.one_picture {
                let cell = vec2((rect.width() - 20.0) / 3.0, 190.0);
                for (n, i) in ORDER.into_iter().enumerate() {
                    let at = rect.min + vec2((n % 3) as f32 * (cell.x + 10.0), (n / 3) as f32 * (cell.y + 10.0));
                    let r = Rect::from_min_size(at, cell);
                    let resp = ui.interact(r, ui.scope_id().with(("part", i)), Sense::click());
                    ui.painter().rect_filled(r, 10.0, if resp.hovered() { theme::RAISED } else { theme::BG });
                    let have = &app.creator.c.parts[i];
                    ui.painter().text(r.center_top() + vec2(0.0, 18.0), egui::Align2::CENTER_CENTER, PART[i], egui::FontId::proportional(13.5), theme::INK);
                    if let Some(p) = have {
                        let t = texture(ui, "thumb", &p.img);
                        let k = ((cell.x - 30.0) / p.img.width() as f32).min(120.0 / p.img.height() as f32);
                        let size = vec2(p.img.width() as f32, p.img.height() as f32) * k;
                        ui.painter().image(t.id(), Rect::from_center_size(r.center() + vec2(0.0, 4.0), size), full_uv(), Color32::WHITE);
                    }
                    let hint = if have.is_some() { "Click to change" } else { "Click to choose a picture" };
                    ui.painter().text(r.center_bottom() - vec2(0.0, 14.0), egui::Align2::CENTER_CENTER, hint, egui::FontId::proportional(11.5), theme::DIM);
                    if resp.clicked() {
                        **want_file = Some(Some(i));
                    }
                }
                return;
            }
            let Some(sheet) = &app.creator.sheet else {
                center_note(ui, rect, "Choose or paste a picture of your whole character, facing left.");
                return;
            };
            let (sw, sh) = (sheet.width() as f32, sheet.height() as f32);
            if app.creator.sheet_tex.is_none() {
                app.creator.sheet_tex = Some(texture(ui, "sheet", sheet));
            }
            let k = (rect.width() / sw).min(rect.height() / sh).min(2.0);
            let shown = Rect::from_center_size(rect.center(), vec2(sw, sh) * k);
            checker(ui.painter(), shown);
            if let Some(t) = &app.creator.sheet_tex {
                ui.painter().image(t.id(), shown, full_uv(), Color32::WHITE);
            }
            let resp = ui.interact(shown, ui.scope_id().with("sheet"), Sense::drag());
            let cr = &mut app.creator;
            let point = resp.interact_pointer_pos().map(|p| [(p.x - shown.left()) / k, (p.y - shown.top()) / k]);
            if resp.drag_started() {
                cr.loop_points.clear();
            }
            if let (true, Some(p)) = (resp.dragged(), point) {
                cr.loop_points.push(p);
            }
            let line: Vec<Pos2> = cr.loop_points.iter().map(|p| shown.min + vec2(p[0], p[1]) * k).collect();
            ui.painter().line(line, Stroke::new(2.0, Color32::from_rgb(0xb0, 0x60, 0xff)));
            if resp.drag_stopped() {
                let poly = std::mem::take(&mut cr.loop_points);
                let i = cr.cropping;
                let done = poly.len() > 4 && cr.sheet.as_ref().is_some_and(|s| cr.c.crop_part(i, s, &poly));
                if done {
                    cr.sel = i;
                    cr.cropping = cr.c.next_empty_part().unwrap_or(i);
                    cr.changed();
                } else {
                    app.toast("Drag a loop around the part.");
                }
            }
        },
    );
    if nothing {
        app.toast("The background is already see-through.");
    }
    if let Some(part) = want_file {
        pick_file(app, ui.ctx(), part);
    }
    if want_paste {
        paste(app);
    }
}

fn pose_step(app: &mut App, ui: &mut Ui) {
    if app.creator.c.parts.iter().all(Option::is_none) {
        center_note(ui, ui.available_rect_before_wrap(), "Add some body parts first.");
        return;
    }
    if app.creator.canvases.is_empty() {
        app.creator.canvases = (0..6).map(|i| app.creator.c.part_canvas(i)).collect();
    }
    let mut problem = None;
    let tick = (ui.input(|i| i.time) / 0.08) as u64;
    ui.ctx().request_repaint_after(std::time::Duration::from_millis(80));
    split_stage(
        ui,
        &mut app.creator,
        |cr, ui| {
            ui.label(dim("Drag the parts into place, and each dot to where that part bends. Face left, arms and legs hanging down."));
            ui.label(RichText::new(PART[cr.sel]).strong());
            let mut moved = false;
            if let Some(p) = &mut cr.c.parts[cr.sel] {
                let top = 3f32.max(p.scale * 1.5);
                moved |= ui.add(egui::Slider::new(&mut p.scale, 0.05..=top).show_value(false).text("Size")).changed();
                moved |= ui.add(egui::Slider::new(&mut p.rot, -180.0..=180.0).show_value(false).text("Turn")).changed();
            }
            if ui.button("My art faces right: flip it").clicked() {
                cr.c.flip_all();
                moved = true;
            }
            for (from, to, label) in [(3, 2, "Copy front arm to back"), (5, 4, "Copy front leg to back")] {
                if ui.button(label).clicked() {
                    if cr.c.copy_limb(from, to) {
                        cr.sel = to;
                        moved = true;
                    } else {
                        problem = Some(format!("Add the {} first.", PART[from].to_lowercase()));
                    }
                }
            }
            if moved {
                cr.changed();
            }
            let (r, _) = ui.allocate_exact_size(vec2(ui.available_width(), 150.0), Sense::hover());
            let shown = Rect::from_center_size(r.center(), vec2(W as f32, H as f32) * 0.46);
            checker(ui.painter(), shown);
            if cr.canvases.len() == 6 {
                let img = cr.c.preview(&cr.canvases, tick);
                let t = texture(ui, "preview", &img);
                ui.painter().image(t.id(), shown, full_uv(), Color32::WHITE);
                cr.preview_tex = Some(t);
            }
        },
        |cr, ui, rect| {
            if cr.canvases.len() != 6 {
                cr.canvases = (0..6).map(|i| cr.c.part_canvas(i)).collect();
            }
            let k = (rect.width() / W as f32).min(rect.height() / H as f32);
            let shown = Rect::from_center_size(rect.center(), vec2(W as f32, H as f32) * k);
            checker(ui.painter(), shown);
            let to_screen = |p: [f32; 2]| shown.min + vec2(p[0], p[1]) * k;
            ui.painter().line_segment([to_screen([0.0, GROUND]), to_screen([W as f32, GROUND])], Stroke::new(2.0, Color32::from_white_alpha(70)));
            if cr.rig_tex.is_none() {
                let mut all = art::blank();
                for i in DRAW {
                    image::imageops::overlay(&mut all, &cr.canvases[i], 0, 0);
                }
                cr.rig_tex = Some(texture(ui, "rig", &all));
            }
            if let Some(t) = &cr.rig_tex {
                ui.painter().image(t.id(), shown, full_uv(), Color32::WHITE);
            }
            let resp = ui.interact(shown, ui.scope_id().with("rig"), Sense::drag());
            let pointer = resp.interact_pointer_pos().map(|p| (p - shown.min) / k).map(|v| pos2(v.x, v.y));
            // where the button went down, not where the pointer is once egui calls it a drag
            let origin = ui.input(|i| i.pointer.press_origin()).map(|p| (p - shown.min) / k).map(|v| pos2(v.x, v.y));
            if resp.drag_started() {
                if let Some(p) = origin {
                    let joint = (0..5).find(|&n| cr.c.parts[n + 1].is_some() && p.distance(pos2(cr.c.joints[n][0], cr.c.joints[n][1])) < 9.0);
                    let under = |i: usize| {
                        cr.c.parts[i].is_some() && cr.canvases[i].get_pixel((p.x.max(0.0) as u32).min(W - 1), (p.y.max(0.0) as u32).min(H - 1))[3] > 40
                    };
                    if let Some(n) = joint {
                        cr.sel = n + 1;
                        cr.drag = Some(Drag::Joint(n));
                    } else if let Some(i) = under(cr.sel).then_some(cr.sel).or_else(|| DRAW.into_iter().rev().find(|&i| under(i))) {
                        cr.sel = i;
                        if let Some(part) = &cr.c.parts[i] {
                            let joint = if i > 0 { cr.c.joints[i - 1] } else { [0.0, 0.0] };
                            cr.drag = Some(Drag::Part { i, from: p, at: [part.x, part.y], joint });
                        }
                    }
                }
            }
            if let (true, Some(p)) = (resp.dragged(), pointer) {
                match cr.drag {
                    Some(Drag::Joint(n)) => {
                        cr.c.joints[n] = [p.x.clamp(0.0, W as f32), p.y.clamp(0.0, H as f32)];
                    }
                    Some(Drag::Part { i, from, at, joint }) => {
                        let d = p - from;
                        if let Some(part) = &mut cr.c.parts[i] {
                            part.x = at[0] + d.x;
                            part.y = at[1] + d.y;
                        }
                        if i > 0 {
                            cr.c.joints[i - 1] = [joint[0] + d.x, joint[1] + d.y];
                        }
                        cr.changed();
                    }
                    None => {}
                }
            }
            if resp.drag_stopped() {
                cr.drag = None;
            }
            for (n, j) in cr.c.joints.iter().enumerate() {
                if cr.c.parts[n + 1].is_none() {
                    continue;
                }
                let color = if n + 1 == cr.sel { Color32::from_rgb(0xff, 0x3d, 0xa0) } else { Color32::from_rgb(0x7a, 0x3d, 0xf0) };
                ui.painter().circle(to_screen(*j), 4.0 * k.max(1.0).min(2.0), color, Stroke::new(1.5, Color32::WHITE));
            }
        },
    );
    if let Some(p) = problem {
        app.toast(p);
    }
}

fn lines_step(app: &mut App, ui: &mut Ui) {
    let all = cats(app);
    if all.is_empty() {
        return;
    }
    let cr = &mut app.creator;
    let done = all.iter().filter(|k| full(&cr.c, k)).count();
    let (bar, _) = ui.allocate_exact_size(vec2(ui.available_width(), 4.0), Sense::hover());
    ui.painter().rect_filled(bar, 2.0, theme::CARD);
    ui.painter().rect_filled(Rect::from_min_size(bar.min, vec2(bar.width() * done as f32 / all.len() as f32, 4.0)), 2.0, theme::LIVE);

    let mut pick = None;
    ui.scope(|ui| {
        ui.spacing_mut().item_spacing.y = 4.0;
        for (group, keys) in CAT_GROUPS {
            ui.horizontal(|ui| {
            let (name, _) = ui.allocate_exact_size(vec2(54.0, 22.0), Sense::hover());
            ui.painter().text(name.left_center(), egui::Align2::LEFT_CENTER, group.to_uppercase(), egui::FontId::proportional(11.0), theme::DIM);
            ui.horizontal_wrapped(|ui| {
                ui.spacing_mut().item_spacing = vec2(4.0, 4.0);
                ui.spacing_mut().button_padding = vec2(7.0, 3.0);
                for &k in keys {
                    let (on, filled) = (cr.cat == k, full(&cr.c, k));
                    // written ones turn green
                    let color = if on { theme::ON_STRONG } else if filled { theme::LIVE } else { theme::DIM };
                    let button = egui::Button::new(RichText::new(cat_info(k).0).color(color).size(12.0))
                        .fill(if on { theme::STRONG } else { theme::CARD })
                        .corner_radius(12)
                        .min_size(vec2(0.0, 22.0));
                    if ui.add(button).clicked() {
                        pick = Some(k.to_owned());
                    }
                }
            });
            });
        }
    });

    let next = |cr: &Creator| {
        let i = all.iter().position(|k| *k == cr.cat).unwrap_or(0);
        let rest: Vec<&String> = all[i + 1..].iter().chain(&all[..i]).collect();
        rest.iter().find(|k| !full(&cr.c, k)).or_else(|| rest.first()).map(|k| (*k).clone())
    };
    // before the text box sees it, or it would add a new line
    if ui.input_mut(|i| i.consume_key(egui::Modifiers::COMMAND, egui::Key::Enter)) {
        pick = next(cr);
    }

    let height = ui.available_height();
    theme::card().show(ui, |ui| {
        ui.set_width(ui.available_width());
        let (label, when) = cat_info(&cr.cat);
        ui.horizontal(|ui| {
            ui.label(RichText::new(label).size(14.5).strong());
            ui.label(dim(format!("Said {when}")));
            ui.with_layout(Layout::right_to_left(Align::Center), |ui| {
                if ui.button("Next empty one").clicked() {
                    pick = next(cr);
                }
                ui.label(dim(format!("{done} of {} done", all.len())));
            });
        });
        let text = cr.c.lines.entry(cr.cat.clone()).or_default();
        let box_height = (height - 100.0).max(50.0);
        let resp = egui::ScrollArea::vertical()
            .max_height(box_height)
            .scroll_bar_visibility(egui::scroll_area::ScrollBarVisibility::AlwaysHidden)
            .show(ui, |ui| {
                ui.add_sized(
                    vec2(ui.available_width(), box_height),
                    egui::TextEdit::multiline(text).hint_text("One line each. Separate them with commas or new lines.").margin(vec2(10.0, 8.0)),
                )
            })
            .inner;
        if std::mem::take(&mut cr.focus_box) {
            resp.request_focus();
        }
        let said = art::split(text);
        egui::ScrollArea::horizontal()
            .id_salt("said")
            .scroll_bar_visibility(egui::scroll_area::ScrollBarVisibility::AlwaysHidden)
            .show(ui, |ui| {
                ui.horizontal(|ui| {
                    ui.set_min_height(24.0);
                    if said.is_empty() {
                        ui.label(dim("Their speech bubbles show up here."));
                    }
                    for line in said {
                        egui::Frame::new().fill(theme::STRONG).corner_radius(11).inner_margin(egui::Margin::symmetric(10, 2)).show(ui, |ui| {
                            ui.add(egui::Label::new(RichText::new(line).color(theme::ON_STRONG).size(12.0)).extend());
                        });
                    }
                });
            });
    });
    if let Some(k) = pick {
        cr.cat = k;
        cr.focus_box = true;
    }
}
