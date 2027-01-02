# How to make a mod

A mod is a small text file (or a folder or zip, if it has its own pictures) that teaches the pets something new: new moves, new things to say, new props they draw in the air, games
that run by themselves, lines in the right-click menu, new skills for the Pet AI. It is written in [Lua](https://www.lua.org/manual/5.4/),
which is an easy language to start with.

## Your first mod, in one minute

1. Open the settings, go to **Mods** and press **Open folder**.
2. Make a new text file there called `hello.lua` and put this in it:

```lua
cw.on("click", function(pet)
  pet:say("hey, stop poking me")
  pet:jump()
end)
```

3. Save it. That's all: it is running already. Click a pet.

Change the file and save it again, and the mod starts again with the new version. If something is wrong with it, the Mods page shows
what and in which line, and a notification says which function failed. Its **See more** button opens the log of your mod, which also shows
how the program got there. `cw.log("anything", 123)` writes to that log. On the Mods page, **Log** opens the one of a mod and **Mod logs** the one of all mods.

The P-80 planes with laser duels, and Guns for Everyone, are built in: switch them on in Settings, Mods. The folder `examples` holds eight finished mods to look at. Copy one next to this file (or press Add on the Mods page) to run it.

| Where the folder is | |
|---|---|
| Windows, Mac, Linux | Settings, Mods, **Open folder** |
| Android | there is no folder to open: press **Add a mod** and pick the `.zip` or `.lua` file |
| In the browser, Haiku | no mods there |

Send your `.lua` file to a friend and they can drop it on the settings window. This README and nothing else in the folder is written anew
when Clockwise starts, so don't keep notes in it.

## A mod with textures: a folder or a zip

Give the mod a folder of its own in the mods folder and put everything it needs in there:

```
mymod/
  manifest.json      what it is called
  main.lua           the code. It starts here
  moves.lua          more code, if you like: require "moves" loads it
  textures/hat.png   your pictures
```

`manifest.json` is what people see on the Mods page. Only `name` is a must:

```json
{
  "name": "My mod",
  "description": "What it does, in a sentence or two",
  "author": "you",
  "version": "1.0"
}
```

It works like that already, and starts again whenever you save one of its files. To give it to somebody, **zip the folder**: the zip goes
into the mods folder as it is (nobody has to unpack it), or drop it on the settings window, or press **Add a mod**. It doesn't matter
whether the zip holds the folder or the files themselves. Names of files may have letters, digits, spaces and `- _ . ( )`. At most 32 MB.

`examples/ufo.zip` is a finished one. How to use the pictures is under [Pictures](#pictures).

**Let an AI write it:** the Mods page has a button **Copy AI prompt**. Paste that into the AI you like and say what mod you want.

## What a mod can't do

No files, no internet, no programs, no clicking or typing, no window titles, nothing you wrote elsewhere (unless you let it read the whole keyboard, see `cw.keys()`). So trying out somebody's mod
can't hurt your computer; the worst it can do is annoy you. A mod that gets stuck or eats too much memory (32 MB) is stopped and
the pets carry on.

## Pets

Get one:

```lua
local trey = cw.pet("Trey")      -- by name, even if they are not on screen
for _, p in ipairs(cw.pets()) do end      -- everybody on screen
for _, p in ipairs(cw.everyone()) do end  -- everybody there is, also your own characters
local p = cw.random_pet()        -- anybody on screen, nil if there is nobody
cw.spawn("Kai")                  -- bring somebody out
```

Tell them what to do. Note the `:`. These answer `true` if they could and `false` if not (being held, dead, in the air...).

| | |
|---|---|
| `p:say("text", seconds)` | a speech bubble (3 seconds if you don't say) |
| `p:walk_to(x, run)` `p:walk(steps, run)` | walk to a place, or some way right (or left: `-200`); `true` as the last one runs |
| `p:walk_to(other)` | over to another pet |
| `p:jump()` `p:leap(x, y)` | jump; jump exactly there |
| `p:throw(right, up)` | flying through the air, about 500 to 3000 |
| `p:ragdoll()` | fall over |
| `p:teleport(x, y)` | be somewhere else (without `y`: same height) |
| `p:sit()` `p:sleep()` `p:wake()` `p:stand()` | |
| `p:free()` | drops whatever it is doing, also a game, a stunt or a tower with others (Clockwise 3.9) |
| `p:dance()` `p:unique()` `p:trick()` | `unique` is what only this one can do |
| `p:wave()` `p:stretch()` `p:shake()` `p:chatter()` | `chatter` says one of their own lines |
| `p:hang()` `p:edge()` `p:climb_up()` `p:climb_down()` `p:ceiling()` `p:underside()` | windows and the top of the screen |
| `p:boost()` `p:group()` `p:pull()` | things that need friends nearby |
| `p:follow()` | follow the mouse |
| `p:hug(o)` `p:talk(o)` `p:tag(o)` `p:greet(o)` | with another pet `o` on the same floor |
| `p:chat(o, {"hi", "hello", "bye"})` | a conversation, line by line, up to 8 |
| `p:laser(o)` `p:laser(o, {color = "purple", damage = 30})` | laser eyes; with a second part it is a `p:beam` |
| `p:beam(o, {...})` | a ray in any colour, see [Beams](#beams) |
| `p:duplicate()` | **a real second one of them**, see [Copies](#copies-and-sizes) |
| `p:resize(1.5)` | bigger or smaller, 0.4 to 2, until they leave |
| `p:special(o)` `p:special(o, "rko")` `p:rko(o)` | their own move, on somebody: see [Their own moves](#their-own-moves-on-others) |
| `p:transform()` | Gurt turns evil, Circuit into the Zandronum Demon, and back. `p.transformed` tells |
| `p:shoot()` `p:patch()` `p:revive()` | gets shot; all better; alive again (`p:revive(true)`: at once, on their feet, no getting up). More under [Weapons, blood and dying](#weapons-blood-and-dying) |
| `p:push(right, up)` | a shove. Works in the air too, on top of the speed they have |
| `p:evil()` `p:evil(true)` | evil mode on or off, or exactly that. `p.is_evil` tells |
| `p:wear("Crown")` `p:take_off("Crown")` `p:undress()` | a wrong name shows the list of everything there is. `p:wearing("Crown")` asks |
| `cw.skin("Kai", "kai.clockchar")` | a sprite pack, see [Sprite packs](#sprite-packs) |
| `p:nearest()` `p:others()` | the closest other pet; all of them, closest first. Both take a biggest distance |
| `p:freeze(3)` | stands still for that many seconds |
| `cw.loop("song.wav")` `cw.sound_stop()` | plays a sound of yours over and over; stops them (or one, by name). `cw.sound` also returns how long the sound is |
| `p:look_at(o)` or `p:look_at(x)` | turn that way |
| `p:poke()` `p:bye()` `p:spawn()` | |
| `p:distance(o)` `p:is("Trey")` | |

Look at them: `p.x` `p.y` (the feet; y grows downwards) `p.vx` `p.vy` `p.name` `p.state` `p.facing` (-1 left, 1 right) `p.out` `p.dead`
`p.on_ground` `p.on_window` `p.floating` `p.sleeping` `p.held` `p.busy` `p.saying` `p.wounds` `p.is_evil` `p.transformed` `p.scale` `p.copy_of` (a name, only for copies) `p.wearing_now` (a list) `p.partner` (a name)
`p.head_x` `p.head_y` `p.hand_x` `p.hand_y` `p.hand_angle` (where the hand on the side they look to really is on the screen in any pose, also while tumbling, and which way that arm
points: 0 ahead, 90 up, -90 down) `p.hp` (100 is healthy, 0 dead) `p.bleeding` `p.width` `p.height` `p.size` `p.left` `p.right` (how far they can walk here) `p.slot` (your own characters).
`p.out` means that the pet **is on the screen** right now, so it is true for everybody you get from `cw.pets()`; it does not mean gone or knocked out (for that: `p.dead`, `p.held`, `not p.on_ground`).
`p.busy` is true while the pet is in the middle of something. When the user picks your menu line, the pet is first made free for you (up to 6 seconds), so your menu function normally does not have to check it.
Only `p.facing = 1` can be set just like that.

You can keep your own notes on a pet: `p.score = 5`.

## Sound, shaking and characters to unlock

```text
cw.sound("hit.wav", 0.5)          volume 0 to 1
cw.loop("music.wav", 0.7)         over and over; cw.sound_stop("music.wav") ends it
cw.volume("music.wav", 0.3)       also while it plays
g.alpha(0.5)                      in draw: what comes after is see-through
cw.shake(15, 0.4)                 pixels, seconds (at most 40 and 5); cw.shake_stop()
cw.has_character("Ember")
cw.import_character("Ember.clockchar")     into the friends list, for good (never twice)
cw.unlock_character("Ember.clockchar", function(name) cw.spawn(name) end)     asks first
```

The `.clockchar` file (from the Character creator) goes in your mod's zip. An imported character stays when the mod goes off, and can
be deleted like any of your own. Shaking moves the pets and what mods show, not the rest of the screen. Changing a volume while a
sound plays may click. Volume works for ordinary 8 and 16 bit .wav files.

## Sprite packs

Give a character the app has a new look. Make it in **Character creator** (six body parts), save it as a file, and put it in your mod
next to `main.lua`:

```text
cw.skin("Kai", "kai.clockchar")
cw.skin("Cici", "cici.clockchar")
```

Zip `main.lua`, `manifest.json` and the files, and add the zip on the Mods page. Poses, ragdolls and lines stay. Switching the mod off
brings the old look back. Up to 8 characters at once. Special forms (like evil Gurt) keep their own look. `cw.skin("Kai")` takes yours back.

## When something happens

`cw.on(name, function)`:

| Name | Your function gets | |
|---|---|---|
| `"click"` `"rub"` | pet | poked with the mouse, petted |
| `"grab"` `"drop"` `"thrown"` | pet | the mouse picks them up, lets go, throws |
| `"land"` `"window"` | pet | back on their feet; on top of a window |
| `"spawn"` `"leave"` `"revive"` | pet | |
| `"shot"` | pet, damage, by | really hurt, by whatever: the user's gun, another pet, a mod. `by` is the pet that did it, if it was your mod, else nil |
| `"die"` | pet, by | |
| `"message"` | name, text, mod | another mod called `cw.send(name, text)` |
| `"state"` | pet, new, old | every change of what they do: `"walk"`, `"sit"`, `"climb"`, `"ragdoll"`... |
| `"say"` | pet, text | about to say something. Return other text to change it, `false` to keep them quiet |
| `"talk"` | pet, text | the user wrote to them. Return an answer, `true` if you dealt with it, or nothing to leave it to the AI |
| `"option"` | id, value | the user changed a setting of your mod |
| `"tick"` | seconds since the last one | many times a second |
| `"second"` `"minute"` | | |
| `"stop"` | | the mod is being switched off: tidy up |

It returns a function that stops listening again.

## Time

```lua
cw.after(5, function() end)            -- once, in 5 seconds
local stop = cw.every(60, function() end)   -- again and again; stop() ends it

cw.run(function()                      -- a little film
  local a, b = cw.pet("Trey"), cw.pet("Kai")
  a:say("watch this") cw.wait(2)
  a:throw(800, 1500)  cw.wait(3)
  b:say("ok wow")
end)
```

Inside `cw.run` you can also wait for something instead of guessing how long it takes:

```lua
cw.run(function()
  local p = cw.pet("Trey")
  p:walk_to(300)
  if not cw.wait_until(function() return p.x < 310 and p.on_ground end, 8) then return end     -- false after 8 seconds
  local finished = p:perform{ pose = "point", seconds = 1 }     -- like p:act, and comes back when it is over. nil: they were busy
  if finished then p:say("done") end
end)
```

`cw.time()` is seconds since the mod started. `cw.clock()` has `.hour .minute .second .day .month .year .weekday` (1 is Sunday).

## Moves of your own

`p:act{ ... }` lets a pet do something nobody has ever done. Everything in it is optional:

```lua
p:act{
  seconds = 6,
  pose = "cheer",                 -- or step
  step = function(p, t)           -- many times a second, t = seconds so far
    p.lift = math.abs(math.sin(t * 5)) * 40     -- how high above the floor
    p.angle = t * 360                           -- turned, in degrees
    p.x = p.x + 2                               -- sliding along
    return "flex", math.floor(t * 4)            -- which pose, which picture of it. return false: finished
  end,
  draw = function(g, t, p)        -- things in the air
    g.disc(0, 150, 12, "red")
  end,
  done = function(p, finished) p:say("tada") end,   -- finished is false if something came in between
}
```

`p.x`, `p.lift`, `p.angle` and `p.hidden` can only be set in there. With a `p.lift` of more than 40 the pet is flying: nobody on the floor
can bump into it or call it to a game, `p.x` may go past the edges of the screen (up to 500), and `p.lift` can be up to 2400. `p:stop()` ends it.

Two switches for daring ones, both for `p:act{ ... }`: `steady = true`, and nobody knocks the pet over in the middle of it; `wrap = true`, and a pet
that flies over the edge of the screen is seen on both sides at once while it crosses. Move it by `cw.screen().width` when its middle is over the edge.

**Poses of your own:** `step` may return a table instead of a name. All in degrees, and whatever you leave out is 0:

```lua
return { lean = 10, nod = -5,             -- the body forward, the head down
  arm = 90, forearm = 45,                 -- the arm on the side they look to: 0 hangs down, 90 straight ahead, 180 up. forearm bends on from there
  back_arm = -30, back_forearm = 20,      -- the other one
  leg = 20, shin = -30, back_leg = -20, back_shin = 0,
  reach = 1.3 }                           -- that much longer an arm, and in front of everything (1 to 2)
```

`return "aim", 30` points the arm 30 degrees up. Steps are 5 degrees fine, and all mods together have 40 different poses at a time, so
move through a few, not through hundreds.

**Poses:** stand walk run sit sleep wave fall leap clap cheer balance jacks point dab flex kick punch shrug guitar march stretch disco
sneeze shiver pull swing hold sip broom bop think conga aim.

**Drawing.** `0, 0` is between the feet, x goes the way the pet looks and y goes up. Most pets are about 120 high. The hand is at
`g.hand_x, g.hand_y`, the head at `g.head_x, g.head_y` and `g.head_r` big. Draw close to the pet; far away is cut off.

| | |
|---|---|
| `g.line(x1, y1, x2, y2, color, width)` `g.disc(x, y, radius, color)` `g.box(x, y, w, h, color)` | with the dark outline the pets have |
| `g.ink(...)` `g.dot(...)` `g.fill(...)` | the same three without it |
| `g.text(x, y, "TEXT", size, color)` | small capital letters and digits |
| `g.bar(x, y, width, part)` | a health bar, `part` from 0 (empty) to 1 (full). A colour and a height may follow |
| `g.sprite(picture, x, y, size)` | pixel art |
| `g.image(image, x, y, height)` | one of your [pictures](#pictures), with its middle at x, y |

Colours: `"red"` and other plain names, `"#ff8800"` or `0xff8800`.

```lua
local fish = cw.sprite([[
  ..bbb..b
  .bwbbbbb
  ..bbb..b
]], { b = "blue", w = "white" })      -- any other letter or a dot is see-through
```

### Pictures

PNG files, up to 2048 x 2048 and see-through where you like. They need a mod that is a folder or a zip.

```
local hat = cw.image("textures/hat.png")
local ufo = cw.image("textures/ufo.png", { columns = 4 })     -- a sheet: 4 pictures next to each other. rows = 2 if there are more below

pet:act{ draw = function(g, t)
  g.image(hat, g.head_x, g.head_y + 20, 30)                   -- 30 high
  g.image(ufo, 0, 180, { width = 110, frame = math.floor(t * 8), angle = 10, flip = true, alpha = 0.8 })
end }

local worn = pet:carry(hat, { at = "head", y = 22, height = 30 })     -- keeps it on, whatever the pet does
worn:change{ angle = 20 }
worn:remove()
```

`frame` counts from 0 and starts over at the end. An `image` has `.width`, `.height` and `.frames`. For `pet:carry` there is `at`
(`"body"`: between the feet, `"head"` or `"hand"`) with `x` and `y` from there, and everything `g.image` knows. A pet can carry 6
pictures; `pet:carry` returns nil if there are more. They are not shown while the pet tumbles about. 64 pictures per mod.
They needn't all fit into memory: the ones nobody has drawn for a while are put away and come back by themselves.

## Platforms and body parts

`cw.platform{ x = 300, y = 500, width = 240 }` makes something solid for pets to stand on, walk along, jump to and get thrown onto, limp limbs and all.
`x`, `y` are its left end and its top, in screen pixels like `cw.screen()`. Only the top is solid, so they can come up through it from below.
It cannot be seen: draw it yourself, for instance with a `cw.thing`. There are 16 at most; it gives `nil` when all are taken. Switching the mod off removes them.

| | |
|---|---|
| `q:move(x, y)` | somewhere else (also `width`, `height`). Move it a little at a time and whoever stands on it rides along; a big jump flings them |
| `q:rotate(degrees)` | tilt it about the middle of its top, clockwise, -80 to 80 (or `angle =` in the table). A tilted one is a slide: limp and thrown pets hit it and slide off, nobody can stand or walk on it |
| `q:remove()` | gone; whoever stood on it falls |
| `q:holds(pet)` | is the pet standing on it |
| `on_land = function(pet, q)` | in the table you give: a pet has landed on it |
| `pet:parts()` | where `head`, `neck`, `hips`, `hand`, `foot`, `elbow`, `knee` are now, each `{x=, y=}`, and the `back_` ones (a one-piece body has only `head` and `feet`) |

```lua
cw.menu("A platform here", function()
  local left, top, right, bottom = cw.screen()
  local q = cw.platform{ x = (left + right) / 2 - 120, y = bottom - 160, width = 240,
                         on_land = function(pet) pet:say("nice ledge") end }
  if q then cw.after(20, function() q:remove() end) end
end)
```

Gravity is `cw.gravity`, and `pet:throw(right, up)` sets a pet moving.

## Copies and sizes

`p:duplicate()` brings out **one more of the same pet**: it walks, talks, fights and does its special move like the first one, and every function works on
it. It is called "Kai 2" and answers to that name in `cw.pet`. `p.copy_of` is the name of the original.

```lua
cw.menu("Duplicate", function(pet)
  local twin = pet:duplicate()                 -- nil if there is no room
  if twin then twin:say("there are two of me now") twin:resize(0.6) else pet:say("too crowded") end
end)
```

Copies take the places of characters of the user's own that are still free, so there are 8 at most, for everybody together. One that says bye is gone for good
(`twin:bye()`), and none are there after a restart. It does not work inside `draw`, `step` or a `"say"` event: use `cw.after(0, function() ... end)`.

## Their own moves on others

`p:special(o)` is what the pet does best, done to somebody: it goes over, waits until they are free and does it. `o` may be a list, then it is one after another; without it the pet picks somebody.

| | |
|---|---|
| `p:special(o)` | Kai takes them flying, Verity's monster grabs them, Trey's laser, Circuit's shotgun, Seth's book... |
| `p:special(o, "rko")` or `p:rko(o)` | everybody can do that |
| `p:special(o, "bones")` `p:special(o, "blasters")` | Loco Sunds |
| `p:special(o, "pounce")` `p:special(o, "smack")` | Evil Gurt (`p:transform()` first) |

`false` if they can't right now; only one pet at a time does this.

## Beams

```lua
local oc = cw.pet("Elite Octagon")
oc:beam(cw.pet("Trey"), { color = "purple", width = 12, life = 0.5, damage = 40 })
oc:beam({ x = 500, y = 200 })                 -- at a place. Without anything: straight ahead
cw.beam(100, 100, 900, 400, { color = "cyan" })     -- only light, from one place on the screen to another
```

`color` `core` (its middle) `width` `life` (seconds) `damage` (0 if you leave it out) `knock` (1; 0: nobody falls over) `from = "hand"` (or a place; else the head) `through = true` (everybody in the way)
`stops = true` (the first one in the way gets it instead) `sound` `hit = function(who)` (return `false` and nothing happens to them). It comes at once: for a charging cannon do a `p:perform` first.

## Things to click

A `cw.thing` with `click = function(it, x, y, button) end` can be clicked (tapped on Android). `x, y` is where, measured like everything you draw in it: `0, 0` is its middle, y goes up. `button` is `"left"` or `"right"`. Return `false`
and it is gone. Only what you have drawn takes clicks, what is see-through does not. So the user can play chess against a pet, press a button, pop a balloon:

```lua
cw.thing{ x = 400, y = 300, radius = 20, life = 30, vy = -40,
  draw = function(g) g.disc(0, 0, 20, "red") end,
  click = function(it) cw.burst(it.x, it.y, { color = "red" }) return false end }
```

## Things to drag

A `cw.thing` with `drag = true` can be dragged, with the mouse or with a finger. While it is held it stays where the pointer is, does not fall and does not run out of `life`. A short press without moving is still a `click`.

| | |
|---|---|
| `drag = true`, or `drag = function(it, x, y) end` | it can be dragged; the function runs at every move |
| `grab = function(it) end` | picked up |
| `drop = function(it, x, y, pet, thing) end` | let go: the pet it was let go on (or nil), and the thing with a `catch` it was let go on (or nil) |
| `throw = true` | keeps flying when it is let go in a swing (a number: that much faster or slower) |
| `catch = function(it, what) end` | something was let go on this one: another thing, or **a pet** the user dragged there (dead ones too). `wide` and `high` say how far it reaches from its middle, else it is `radius` |

In all of them `return false` takes the thing away. `it.held` is true while it is held. A bed that heals whoever you put on it, and a pill to drag onto a pet:

```lua
cw.thing{ x = 400, y = cw.screen().bottom - 20, wide = 60, high = 30, reach = 70, life = 1e9, drag = true,
  draw = function(g) g.fill(-55, -10, 110, 14, "white") g.fill(-55, 4, 24, 8, "skyblue") end,
  catch = function(it, who) if who.heal then who:revive() who:heal() end end }

cw.thing{ x = 700, y = 300, radius = 10, life = 1e9, drag = true,
  draw = function(g) g.disc(0, 0, 9, "red") end,
  drop = function(it, x, y, pet) if pet then pet:heal() pet:say("yum") return false end end }
```

## Let the user type something

`pet:input(question, function(text, pet) end)` opens the text box above that pet, with the name of your mod and the question in it. `text` is what was typed, or `nil` if the box was closed. It returns `false` if it is not possible right now
(another box is open, the pet is busy with a job or dead): only one at a time. `cw.input(question, f)` takes any pet. It works on Android too, and without an API key.

```lua
cw.menu("Name the patient", function(pet)
  pet:input("What is the patient called?", function(name) if name then cw.store.patient = name pet:say("hello " .. name) end end)
end)
```

## Ask with buttons

Asking something is ready-made, with up to 6 buttons:

```lua
cw.pet("Trey"):ask("Wanna dance?", { "Yes", "No" }, function(answer) if answer == "Yes" then cw.pet("Trey"):dance() end end, { seconds = 15 })
cw.ask("Who wins?", { "Trey", "Kai" }, function(answer) end)      -- in the middle of the screen
```

`answer` is nil if nobody pressed anything. Your thing decides when to be drawn again if it has `quiet = true`: `it:draw_again()` (saves work with a big board).

## Something in their hand

`p:hold(what)` puts a thing in the hand they stretch forward. It is always where the hand is and turns with the arm: walking, aiming, dancing, tumbling
down the screen. **Use this for everything a pet holds.** Don't place a `cw.thing` next to the pet yourself: that looks glued to the air.

```lua
local p = cw.pet("Trey")
local gun = p:hold("pistol")                   -- also "shotgun", "machine gun", "knife". They look like the real thing already
if gun then                                    -- nil if they are not there or dead
  gun:change{ angle = 45, size = 1.5 }
  local x, y, angle = gun:tip()                -- the end of it on the screen (reach_out = 30 in the options says how long it is)
  gun:drop()                                   -- or gun:remove()
end
p:hold(cw.sprite("aabbbb", { a = "brown", b = "gold" }), { pixel = 3, x = 8 })      -- your own sprite. x, y: moved along the arm and across it
p:hold(function(g, t) g.line(0, 0, 30, 0, "gold", 4) end)        -- your own drawing. 0, 0 is the hand, x goes on the way the arm points, y is up from it
```

A picture works as well: `p:hold(cw.image("sword.png"), { height = 40, angle = 20 })`. `p:holding()` is what they hold now, or nil.

One thing at a time. Who dies drops it (`drops = false`: keeps it). `reach = 60` is how far from the hand it is drawn at most.

## Weapons, blood and dying

The program has all of it already: use it instead of drawing your own blood or counting your own health.

```lua
local p, o = cw.pet("Trey"), cw.pet("Kai")
p:hold("pistol")
p:shoot_at(o, { shots = 3, damage = 25 })      -- looks at them, lifts the arm, aims, fires, lowers it. The knife runs over and stabs
```

| | |
|---|---|
| `p:shoot_at(o, {shots, every, damage, spread, say, done})` | the whole performance (it is a `p:act`, so `false` if they are busy) |
| `p:fire(o)` `p:fire({x=, y=})` `p:fire()` | one shot from what they hold, at once and in any move: a flash, the sound, a bullet that hits for real. `damage` `speed` `spread` `color` `sound` `hit = function(it, pet)` |
| `p:shot{ weapon = "pistol", damage = 25, x = , y = , from = o }` | they are hit, by whatever you like: a wound right there that bleeds, a scream, they stagger or fall over, the others run. The dead can be hit too. `stand = true`: goes on with what they do unless it kills them |
| `p:damage(25, by)` | takes that much without a wound |
| `p:kill(by)` | dead. They fall, a pool of blood grows, the others mourn, until `p:revive()` or the user does it |
| `p:bleed(20)` `p:bleed{ count = 20, x = , y = , angle = 90, power = 1 }` | blood flies out of them (oil out of robots) |
| `cw.blood(x, y, { count = 20, angle = 90 })` `cw.clean()` | blood anywhere; wipes everything clean |

`p.hp` is the real health, from 100 to 0; `p:patch()` heals it. `p:hurt()` below is only a game: a bar, and at 0 they fall over and get up again.
A full example is `examples/guns.lua`.

## Things that fly around by themselves

`cw.thing{ ... }` puts something on the screen that belongs to nobody: a ball, a bullet, a cloud. With `behind = true` the pets are drawn in front of it (a bed, a doorway, a background); without it, it is in front of them. Up to 96 for all mods together. Only `x`, `y` and
`image` or `draw` are needed:

```lua
local p = cw.pet("Trey")
cw.thing{
  x = p.x, y = p.head_y,          -- where on the screen
  vx = 1200 * p.facing, vy = 0,   -- how fast, a second. There is also spin (degrees a second), gravity (true or a number) and bounce (0 to 1)
  life = 4,                       -- seconds
  radius = 6, reach = 20,         -- how big it is for hitting, how far it is drawn at most (up to 320)
  from = p,                       -- goes through this pet
  draw = function(g, t) g.dot(0, 0, 6, "yellow") end,     -- 0, 0 is its middle. Or image = cw.image("ball.png"), height = 30
  hit = function(it, pet) pet:hurt(20) end,               -- it touches a pet. Return true to fly on
}
```

`step = function(it, t, dt)` runs many times a second (return `false`: gone), `land` when it touches the floor (with `windows = true` also the top of a window), `touch = function(it, other)` when it meets another thing of your mod, `gone` at the end. `it.x`, `it.vx`, `it.angle`,
`it.alpha` and the others can be changed at any time; `it:push(vx, vy)` and `it:remove()` do what they say.

| | |
|---|---|
| `cw.explode(x, y, {size = 100, power = 1, damage = 40})` | boom: whoever is close is thrown. `except = pet` spares one, and nobody in a `steady` move is thrown, `sound = false` is a quiet one |
| `cw.burst(x, y, {count = 20, speed = 200, life = 1, colors = {"red", "gold"}, gravity = 1})` | sparks, smoke, confetti. `angle` and `spread` for one direction |
| `cw.sound("pistol")` | also `"machine gun"` `"shotgun"` `"knife"` `"laser"`, or a `.wav` file of your mod. Quiet when the user switched the gunshot sound off |
| `cw.near(x, y, distance, except)` | a list of the pets around there, the nearest first |
| `cw.ray(x1, y1, x2, y2, except)` | the first pet in the way from one point to the other, and where: `local o, x, y = cw.ray(...)` |
| `p:hurt(20)` `p:heal(20)` `p:health()` | for games: everybody has 100. A bar shows it for a moment; at 0 they fall over and start again. `cw.on("hurt", ...)` gets the pet and how much, `cw.on("knocked_out", ...)` the pet |

## Menu, settings, remembering

```lua
cw.mod{ name = "My mod", about = "What it does", author = "you", version = "1" }

local line = cw.menu("Do the thing", function(pet) pet:dance() end)   -- in everybody's right-click menu
cw.menu("Laser this one", function(pet) cw.pet("Trey"):laser(pet) end, { group = "Octagon" })        -- in a sub-menu. A mod with more than 4 lines gets one with its name by itself
cw.menu("Eight sides", function(pet) pet:trick() end, { only = "Elite Octagon" })    -- only in this pet's menu (its copies count too)
line:label("Do it again")  line:check(true)  line:remove()

-- on the Mods page, under your mod. Each gives a function that returns the value, also cw.opt.speed and so on
local loud  = cw.option{ id = "loud",  name = "Loud", default = true }
local speed = cw.option{ id = "speed", name = "Speed", default = 5, min = 1, max = 10, step = 1 }
local mood  = cw.option{ id = "mood",  name = "Mood", choices = { "happy", "sad" }, default = "happy" }
local words = cw.option{ id = "words", name = "Greeting", default = "hi", about = "Said every morning" }

cw.store.points = (cw.store.points or 0) + 1      -- still there tomorrow. Text, numbers, true/false and tables of those
```

## New skills for the Pet AI

```lua
cw.tool{
  name = "juggle",                       -- letters, digits and _
  about = "you juggle some balls",       -- how the AI knows when to use it
  run = function(pet, text) pet:act{ pose = "hold", seconds = 5 } end,   -- text is what the AI wants to add, maybe ""
}
```

Now "can you juggle?" works. **Pets can do things** has to be on in Pet AI. Up to 16 for all mods together.

## The world

| | |
|---|---|
| `cw.screen()` | `.left .top .right .bottom .width .height` |
| `cw.windows()` | the places to stand on: a list of `.left .right .y` |
| `local x, y = cw.mouse()` | |
| `local k = cw.keys()` | which game keys are held: `k.left`, `k.right`, `k.up`, `k.down`, `k.w`, `k.a`, `k.s`, `k.d`, `k.space`. Always false on Android, where there is no keyboard to read. Held ones are there in capitals too: `k.LEFT`, `k.W`, `k.SPACE`. On Windows the user can also allow the rest, with **Read the whole keyboard** under the mod on the Mods page (it shows up once the mod has called `cw.keys()`, and is off at first): then `k.A` to `k.Z`, `k.SHIFT`, `k.ENTER`, `k.ESC`, `k.CTRL` and `k.TAB` are `true` while held. Say so in your mod if it needs them |
| `cw.channels()` | how many sounds can play at once: 32 on Windows, 24 on Mac and Linux, 6 on Android |
| `cw.gravity(1)` `cw.bounce(1)` `cw.speed(1)` | gravity 0 to 5, bounce 0 to 2.4, speed 0.05 to 1. Without a number: what it is. `cw.gravity(false)` gives it back to the user |
| `cw.notify("title", "text")` | a notification, one a minute at most (not on Android) |
| `cw.send(name, text)` | tells the other mods something: they get it with `cw.on("message", function(name, text, from) end)` |
| `cw.log(...)` or `print(...)` | a line in the mod's log |
| `cw.version` `cw.api` | of Clockwise; `cw.api` is 7 (pictures came with 2; flying, things, explosions, sounds and health with 3; hands, own poses, weapons, blood, `cw.near`, `cw.ray` and messages with 4; copies, sizes, clicks, beams, `p:special`, `p:perform`, `cw.wait_until` and sub-menus with 5; dragging things and text boxes with 6; `cw.keys()` and `cw.channels()` with 7) |

From Lua itself there are `string`, `table`, `math`, `utf8`, `coroutine`, `pcall`, `load` for text, and so on, but no `io` or `os`.

## If it doesn't work

- **"has to be a pet (did you write . instead of : ?)"**: `p:say("hi")`, not `p.say("hi")`.
- **"took too long"**: a loop that never ends. Use `cw.every` or `cw.run` with `cw.wait`.
- **Nothing happens**: they were busy. Look at what the call returned, and try again later.
- **It worked and then stopped**: a mod that keeps failing is stopped. The Mods page says why; saving the file starts it again.

---
Mods run on Lua 5.4. Copyright (C) 1994-2024 Lua.org, PUC-Rio. Permission is hereby granted, free of charge, to any person obtaining a
copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without
limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
persons to whom the Software is furnished to do so, subject to the following conditions: The above copyright notice and this permission
notice shall be included in all copies or substantial portions of the Software. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
