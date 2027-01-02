//! Friends, General, Gun and rope, Physics, My characters.
use crate::theme::{self, card, choice, dim, primary, section, segmented, switch};
use crate::{App, Tab};
use eframe::egui::{self, pos2, vec2, Align, Align2, FontId, Layout, RichText, Sense, Stroke, Ui};
use serde_json::Value;
use std::time::{Duration, Instant};

pub fn page(app: &mut App, ui: &mut Ui) {
    match app.tab {
        Tab::Friends => friends(app, ui),
        Tab::Ai => crate::ai::page(app, ui),
        Tab::Mods => crate::mods::page(app, ui),
        Tab::Perms => crate::mods::permissions(app, ui),
        Tab::Updates => crate::ai::updates(app, ui),
        Tab::Credits => crate::ai::credits(app, ui),
        Tab::General => general(app, ui),
        Tab::Play => play(app, ui),
        Tab::Physics => physics(app, ui),
        Tab::Gallery => gallery(app, ui),
        Tab::Creator => {}
        Tab::Persona => persona(app, ui),
    }
}

/* what the pets' AI is told about one of them; yours instead of the built-in one */
fn persona(app: &mut App, ui: &mut Ui) {
    heading(ui, "Personality", |_| {});
    let p = app.state["persed"].clone();
    if !p.is_object() {
        return;
    }
    let who = num(&p["who"]);
    let id = egui::Id::new("persona");
    let mut held: (i64, String) = ui.data_mut(|d| d.get_temp(id)).unwrap_or((-1, String::new()));
    if held.0 != who {
        held = (who, text(&p["text"]).to_owned());
    }
    card().show(ui, |ui| {
        ui.set_width(ui.available_width());
        egui::ComboBox::from_id_salt("persona who").selected_text(text(&p["name"])).show_ui(ui, |ui| {
            for f in app.state["friends"].as_array().into_iter().flatten() {
                if ui.selectable_label(num(&f["who"]) == who, text(&f["name"])).clicked() {
                    app.link.send(format!("aipedit {}", num(&f["who"])));
                }
            }
        });
        ui.label("How they talk and act when Pet AI is on. Their ready-made lines stay the same.");
        ui.add(egui::TextEdit::multiline(&mut held.1).char_limit(600).desired_rows(10).desired_width(f32::INFINITY));
        ui.horizontal(|ui| {
            if ui.button("Save").clicked() {
                app.link.send(format!("aipsave {who}\n{}", held.1));
                app.toast("Saved");
            }
            if ui.button("Reset").clicked() {
                app.link.send(format!("aipsave {who}\n"));
                held.0 = -1;
                app.toast("Back to the original");
            }
        });
    });
    section(ui, "What they remember");
    card().show(ui, |ui| {
        ui.set_width(ui.available_width());
        for (title, key) in [("Their notebook", "notes"), ("What you two said", "chat")] {
            ui.label(RichText::new(title).strong());
            let t = text(&p[key]);
            ui.label(if t.is_empty() { "Nothing yet." } else { t });
        }
    });
    ui.data_mut(|d| d.insert_temp(id, held));
}

pub fn heading(ui: &mut Ui, title: &str, right: impl FnOnce(&mut Ui)) {
    ui.horizontal(|ui| {
        ui.label(RichText::new(title).heading().strong().color(theme::INK));
        ui.with_layout(Layout::right_to_left(Align::Center), right);
    });
    ui.add_space(8.0);
}

pub fn text(v: &Value) -> &str {
    v.as_str().unwrap_or("")
}

pub fn num(v: &Value) -> i64 {
    v.as_i64().unwrap_or(0)
}

fn names(v: &Value) -> Vec<&str> {
    v.as_array().into_iter().flatten().filter_map(Value::as_str).collect()
}

fn friends(app: &mut App, ui: &mut Ui) {
    let all = app.friends();
    let (out, away): (Vec<_>, Vec<_>) = all.iter().partition(|f| f["out"] == 1);
    heading(ui, "Friends", |ui| {
        if ui.button("Quit Clockwise").clicked() {
            app.cmd(app.id("quit"), -1);
        }
        if !out.is_empty() && ui.button("Send everyone away").clicked() {
            app.cmd(app.id("byeAll"), -1);
        }
        if !away.is_empty() && primary(ui, "Bring everyone").clicked() {
            ui.data_mut(|d| d.insert_temp(egui::Id::new("bring warn"), true));
        }
    });
    if ui.data(|d| d.get_temp(egui::Id::new("bring warn")).unwrap_or(false)) {
        card().show(ui, |ui| {
            ui.set_width(ui.available_width());
            ui.label(RichText::new("You will probably lag really bad!").strong());
            ui.label("Would you like to bring just half instead?");
            ui.horizontal(|ui| {
                let half = primary(ui, "Just half").clicked();
                let all = ui.button("Everyone anyway").clicked();
                if half || all {
                    app.link.send(if half { "bringhalf" } else { "bringall" });
                }
                if ui.button("Cancel").clicked() || half || all {
                    ui.data_mut(|d| d.insert_temp(egui::Id::new("bring warn"), false));
                }
            });
        });
    }
    if !out.is_empty() {
        section(ui, "On screen");
    }
    for f in &out {
        let who = num(&f["who"]);
        card().inner_margin(egui::Margin::symmetric(12, 9)).show(ui, |ui| {
            ui.set_width(ui.available_width());
            ui.horizontal(|ui| {
                app.face(ui, who, vec2(42.0, 52.0));
                ui.add_space(4.0);
                ui.vertical(|ui| {
                    ui.horizontal(|ui| {
                        let (dot, _) = ui.allocate_exact_size(vec2(7.0, 16.0), Sense::hover());
                        ui.painter().circle_filled(dot.center(), 3.5, theme::LIVE);
                        ui.label(RichText::new(text(&f["name"])).strong().color(theme::INK));
                    });
                    ui.horizontal_wrapped(|ui| {
                        ui.spacing_mut().item_spacing.x = 5.0;
                        ui.spacing_mut().button_padding = vec2(9.0, 4.0);
                        for (label, id) in [("Say something", "say"), ("Wave", "wave"), ("Sit", "sit"), ("Do a trick", "trick"), ("Follow cursor", "follow")] {
                            if ui.button(label).clicked() {
                                app.cmd(app.id(id), who);
                            }
                        }
                        if ui.button("Edit personality").clicked() {
                            app.link.send(format!("aipedit {who}"));
                            app.tab = Tab::Persona;
                        }
                        if choice(ui, f["def"] == 1, "Starts with app").clicked() {
                            app.cmd(app.id("def"), who);
                        }
                        if ui.button("Send away").clicked() {
                            app.cmd(app.id("bye"), who);
                        }
                    });
                });
            });
        });
    }
    if away.is_empty() {
        return;
    }
    section(ui, "Click someone to bring them out");
    let columns = ((ui.available_width() + 7.0) / 99.0).floor().max(1.0);
    let width = (ui.available_width() - 7.0 * (columns - 1.0)) / columns;
    ui.spacing_mut().item_spacing = vec2(7.0, 7.0);
    ui.horizontal_wrapped(|ui| {
        for f in &away {
            let who = num(&f["who"]);
            let (rect, resp) = ui.allocate_exact_size(vec2(width, 80.0), Sense::click());
            ui.painter().rect_filled(rect, 10.0, if resp.hovered() { theme::RAISED } else { theme::CARD });
            app.paint_face(ui.painter(), who, egui::Rect::from_center_size(pos2(rect.center().x, rect.top() + 33.0), vec2(42.0, 52.0)));
            // a long name gets smaller letters
            let name = |size: f32| ui.painter().layout_no_wrap(text(&f["name"]).to_owned(), FontId::proportional(size), theme::INK);
            let mut line = name(12.0);
            if line.size().x > width - 8.0 {
                line = name((12.0 * (width - 8.0) / line.size().x).max(8.0));
            }
            ui.painter().with_clip_rect(rect).galley(pos2(rect.center().x, rect.bottom() - 11.0) - line.size() / 2.0, line, theme::INK);
            if resp.clicked() {
                app.cmd(app.id("bring") + who, -1);
            }
        }
    });
}

/// one line of a settings list: the name on the left, the control on the right
pub fn setting(ui: &mut Ui, label: &str, control: impl FnOnce(&mut Ui)) {
    ui.horizontal(|ui| {
        ui.set_min_height(34.0);
        ui.label(label);
        ui.with_layout(Layout::right_to_left(Align::Center), control);
    });
}

fn toggle(app: &App, ui: &mut Ui, label: &str, on: bool, id: &str) {
    setting(ui, label, |ui| {
        if switch(ui, on).clicked() {
            app.cmd(app.id(id), -1);
        }
    });
}

pub fn list(ui: &mut Ui, content: impl FnOnce(&mut Ui)) {
    card().show(ui, |ui| {
        ui.set_width(ui.available_width());
        content(ui);
    });
}

fn general(app: &mut App, ui: &mut Ui) {
    heading(ui, "General", |_| {});
    let s = app.state.clone();
    list(ui, |ui| {
        setting(ui, "Size", |ui| {
            if let Some(i) = segmented(ui, &["Tiny", "Medium", "Big"], num(&s["size"]) as usize) {
                app.cmd(app.id(["tiny", "medium", "big"][i]), -1);
            }
        });
        if s.get("cgrab").is_some() {
            toggle(app, ui, "Friends may grab the cursor", s["cgrab"] == 1, "cgrab");
        }
        toggle(app, ui, "Friends may mess with your windows", s["winmove"] == 1, "winmove");
        toggle(app, ui, "Verity introduces himself out loud", s["voice"] == 1, "voice");
        toggle(app, ui, "Verity cheese pull", s["cheese"] == 1, "cheese");
        toggle(app, ui, "Bread can zap friends", s["zap"] == 1, "zap");
        toggle(app, ui, "Clockwise can actually kill", s["kill"] == 1, "kill");
        if num(&s["thru"]) >= 0 {
            toggle(app, ui, "Friends go through to other monitors", s["thru"] == 1, "thru");
        }
        if num(&s["thru"]) == 1 {
            toggle(app, ui, "    also when you throw them", s["thruThrow"] == 1, "thruThrow");
        }
        if num(&s["discord"]) >= 0 {
            toggle(app, ui, "Show on Discord", s["discord"] == 1, "discord");
        }
        setting(ui, "Open this window when Clockwise starts", |ui| {
            if switch(ui, s["launch"] == 1).clicked() {
                app.link.send("launch");
            }
        });
    });
}

fn play(app: &mut App, ui: &mut Ui) {
    heading(ui, "Gun and rope", |_| {});
    let s = app.state.clone();
    section(ui, "Gun");
    list(ui, |ui| {
        toggle(app, ui, "Gun mode (click a friend to shoot)", s["gun"] == 1, "gun");
        toggle(app, ui, "Gunshot sound", s["gunSound"] == 1, "gunSound");
        setting(ui, "Weapon", |ui| {
            if let Some(i) = segmented(ui, &names(&s["weapons"]), num(&s["weapon"]) as usize) {
                app.cmd(app.id("weapon") + i as i64, -1);
            }
        });
        setting(ui, "Aftermath", |ui| {
            if ui.button("Revive everyone").clicked() {
                app.cmd(app.id("revive"), -1);
            }
            if ui.button("Clean up").clicked() {
                app.cmd(app.id("clean"), -1);
            }
        });
    });
    if s["ids"].get("rope").is_none() {
        return;
    }
    section(ui, "Rope on your cursor");
    list(ui, |ui| {
        ui.horizontal_wrapped(|ui| {
            ui.label("Tie on");
            for f in app.friends().iter().filter(|f| f["out"] == 1) {
                if choice(ui, f["rope"] == 1, text(&f["name"])).clicked() {
                    app.cmd(app.id("rope") + num(&f["who"]), -1);
                }
            }
        });
        setting(ui, "Length", |ui| {
            if let Some(i) = segmented(ui, &names(&s["ropeLens"]), num(&s["ropeLen"]) as usize) {
                app.cmd(app.id("ropeLen") + i as i64, -1);
            }
        });
        if ui.button("Untie everyone").clicked() {
            app.cmd(app.id("ropeClear"), -1);
        }
    });
}

fn physics(app: &mut App, ui: &mut Ui) {
    heading(ui, "Physics", |_| {});
    let s = app.state.clone();
    list(ui, |ui| {
        for (g, group) in s["physics"].as_array().into_iter().flatten().enumerate() {
            setting(ui, text(&group["name"]), |ui| {
                if let Some(o) = segmented(ui, &names(&group["opts"]), num(&group["sel"]) as usize) {
                    app.cmd(app.id("set") + g as i64 * 10 + o as i64, -1);
                }
            });
        }
    });
}

fn gallery(app: &mut App, ui: &mut Ui) {
    let mine: Vec<Value> = app.friends().into_iter().filter(|f| num(&f["slot"]) >= 0).collect();
    heading(ui, "My characters", |ui| {
        ui.label(dim(format!("{} of 8", mine.len())));
        if ui.button("Import").clicked() {
            crate::pick::open(app, ui.ctx(), "Clockwise characters", &["clockchar"], |app, path| app.import(path));
        }
    });
    ui.label(dim("Export makes a .clockchar file you can send to anyone. They open it with Import, or drop it on this window."));
    if app.delete_armed.is_some_and(|(_, at)| at.elapsed() > Duration::from_secs(4)) {
        app.delete_armed = None;
    }
    let columns = ((ui.available_width() + 10.0) / 176.0).floor().max(1.0) as usize;
    let width = (ui.available_width() - 10.0 * (columns as f32 - 1.0)) / columns as f32;
    let cards = mine.len() + usize::from(mine.len() < 8);
    ui.spacing_mut().item_spacing = vec2(10.0, 10.0);
    for row in 0..cards.div_ceil(columns) {
        ui.horizontal(|ui| {
            for i in row * columns..((row + 1) * columns).min(cards) {
                let (rect, resp) = ui.allocate_exact_size(vec2(width, 240.0), Sense::click());
                let Some(f) = mine.get(i) else {
                    let p = ui.painter();
                    let edge = if resp.hovered() { theme::DIM } else { theme::LINE };
                    p.rect_stroke(rect, 12.0, Stroke::new(1.0, edge), egui::StrokeKind::Inside);
                    p.text(rect.center() - vec2(0.0, 8.0), Align2::CENTER_CENTER, "+ New character", FontId::proportional(14.0), theme::INK);
                    let hint = if mine.is_empty() { "Make your first one" } else { "Make another" };
                    p.text(rect.center() + vec2(0.0, 14.0), Align2::CENTER_CENTER, hint, FontId::proportional(12.0), theme::DIM);
                    if resp.clicked() {
                        app.creator = Default::default();
                        app.tab = Tab::Creator;
                    }
                    continue;
                };
                mine_card(app, ui, rect, f);
            }
        });
    }
}

fn mine_card(app: &mut App, ui: &mut Ui, rect: egui::Rect, f: &Value) {
    let (who, slot) = (num(&f["who"]), num(&f["slot"]) as usize);
    ui.painter().rect_filled(rect, 12.0, theme::CARD);
    if app.fresh_slot == Some(slot) {
        ui.painter().rect_stroke(rect, 12.0, Stroke::new(2.0, theme::LIVE), egui::StrokeKind::Inside);
    }
    app.paint_face(ui.painter(), who, egui::Rect::from_center_size(pos2(rect.center().x, rect.top() + 58.0), vec2(72.0, 90.0)));
    let p = ui.painter().with_clip_rect(rect);
    p.text(pos2(rect.center().x, rect.top() + 114.0), Align2::CENTER_CENTER, text(&f["name"]), FontId::proportional(14.0), theme::INK);
    let action = app.state["actions"].as_array().into_iter().flatten().find(|a| a["id"] == f["action"]).map(|a| text(&a["name"]).to_owned());
    p.text(pos2(rect.center().x, rect.top() + 132.0), Align2::CENTER_CENTER, action.unwrap_or_default(), FontId::proportional(11.5), theme::DIM);

    let place = |y: f32, x: f32, w: f32| egui::Rect::from_min_size(pos2(rect.left() + x, rect.top() + y), vec2(w, 26.0));
    let out = f["out"] == 1;
    let button = egui::Button::new(RichText::new(if out { "Send away" } else { "Bring out" }).color(if out { theme::INK } else { theme::ON_STRONG }));
    let button = if out { button } else { button.fill(theme::STRONG) };
    if ui.place(place(146.0, 12.0, rect.width() - 24.0), button).clicked() {
        if out {
            app.cmd(app.id("bye"), who);
        } else {
            app.cmd(app.id("bring") + who, -1);
        }
    }
    let half = (rect.width() - 30.0) / 2.0;
    if ui.place(place(176.0, 12.0, half), egui::Button::new("Edit")).clicked() {
        app.export = None;
        app.link.send(format!("get {slot}"));
    }
    let armed = app.delete_armed.is_some_and(|(s, _)| s == slot);
    if ui.place(place(176.0, 18.0 + half, half), egui::Button::new("Export")).clicked() {
        app.export = Some((slot, text(&f["name"]).to_owned()));
        app.link.send(format!("get {slot}"));
    }
    if ui.place(place(206.0, 12.0, rect.width() - 24.0), egui::Button::new(if armed { "Sure?" } else { "Delete" })).clicked() {
        if armed {
            app.delete_armed = None;
            app.link.send(format!("delete {slot}"));
        } else {
            app.delete_armed = Some((slot, Instant::now()));
            app.toast(format!("Press again to remove {} for good.", text(&f["name"])));
        }
    }
}
