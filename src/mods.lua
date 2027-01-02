-- What every mod starts with: the `cw` table. Runs before the mod itself, once per mod. `C` is what the program offers (mods.h);
-- a mod never gets hold of it. Everything needed later is kept in locals, so that a mod changing string or table only hurts itself.
local C = ...
local type, tostring, tonumber, pairs, ipairs, pcall, error, select, setmetatable, rawget, rawset, load =
      type, tostring, tonumber, pairs, ipairs, pcall, error, select, setmetatable, rawget, rawset, load
local fmt, sub, gsub, lower, concat, sort, pack, unpack, floor, huge, mtype =
      string.format, string.sub, string.gsub, string.lower, table.concat, table.sort, table.pack, table.unpack, math.floor, math.huge, math.type
local co_new, co_resume, co_yield, co_status, co_running = coroutine.create, coroutine.resume, coroutine.yield, coroutine.status, coroutine.running
local H, cw = {}, {}

local function need(v, t, what, level) if type(v) ~= t then error(what .. " has to be a " .. t .. ", not " .. type(v), (level or 2) + 1) end return v end

-- things that change the pets wait for the next tick when the program is in the middle of something (saying a line, drawing)
local later = {}
local function M(f)
  return function(...)
    if not C.busy() then return f(...) end
    if #later > 200 then return false end
    local a = pack(...)
    later[#later + 1] = function() f(unpack(a, 1, a.n)) end
    return true
  end
end

---------------------------------------------------------------- pets
local Pet, objects = {}, {}
local function wrap(id) if not id or id < 0 then return nil end return objects[id] end
local function idof(p, what)
  local id = type(p) == "table" and rawget(p, "id")
  if not id then error((what or "this") .. " has to be a pet (did you write . instead of : ?)", 3) end
  return id
end
local meta = {
  __index = function(p, k) local m = Pet[k]; if m ~= nil then return m end return C.get(rawget(p, "id"), k) end,
  __newindex = function(p, k, v)
    if C.settable(k) then C.set(rawget(p, "id"), k, v)
    elseif type(k) == "string" and C.known(k) then error("pet." .. k .. " can only be read", 2)
    else rawset(p, k, v) end                              -- a mod's own notes about a pet
  end,
  __tostring = function(p) return C.name(rawget(p, "id")) end, __metatable = false,
}
for i = 0, C.count() - 1 do objects[i] = setmetatable({ id = i }, meta) end

local function simple(name) return M(function(p) return C.act(idof(p), name) end) end
for _, n in ipairs { "free", "wave", "follow", "jump", "sit", "hang", "edge", "climb_up", "climb_down", "boost", "ceiling", "underside", "shake", "pull", "stretch",
                     "group", "trick", "unique", "dance", "ragdoll", "shoot", "patch", "undress", "sleep", "wake", "stand", "bye", "chatter", "transform", "poke" } do Pet[n] = simple(n) end
Pet.revive = M(function(p, instant) return C.act(idof(p), instant and "revive_now" or "revive") end)
function Pet.say(p, text, seconds) idof(p); if C.busy() then local t = tostring(text); later[#later + 1] = function() C.say(p.id, t, seconds or 3) end return true end return C.say(p.id, tostring(text), seconds or 3) end
Pet.walk_to = M(function(p, to, run) if type(to) == "table" then return C.act(idof(p), "visit", idof(to)) end return C.act(idof(p), run and "run_to" or "walk_to", need(to, "number", "where to walk")) end)
Pet.walk = M(function(p, steps, run) return C.act(idof(p), run and "run_to" or "walk_to", C.get(idof(p), "x") + need(steps, "number", "how far")) end)
Pet.throw = M(function(p, right, up) return C.act(idof(p), "throw", right or 0, up or 0) end)
Pet.leap = M(function(p, x, y) return C.act(idof(p), "leap", need(x, "number", "x"), need(y, "number", "y")) end)
Pet.teleport = M(function(p, x, y) return C.act(idof(p), "teleport", need(x, "number", "x"), y or -1e9) end)
for _, n in ipairs { "talk", "hug", "tag", "greet", "laser" } do Pet[n] = M(function(p, o) return C.act(idof(p), n, idof(o, "the other one")) end) end
Pet.evil = M(function(p, on) if on ~= nil and (on and true or false) == C.get(idof(p), "is_evil") then return true end return C.act(idof(p), "evil") end)
-- one more of the same: a real pet of its own. nil if all the places are taken
function Pet.duplicate(p) if C.busy() then error("pet:duplicate does not work inside draw, say or step; use cw.after(0, function() ... end)", 2) end return wrap(C.copy(idof(p))) end
Pet.resize = M(function(p, k) return C.resize(idof(p), k or 1) or false end)
-- their own move on others, one after another: "" (what only this one can do), "rko", "throw", "bones", "blasters", "pounce", "smack"
Pet.special = M(function(p, who, how)
  if type(who) == "string" then who, how = nil, who end
  local l = {}; if who ~= nil then if rawget(who, "id") then l[1] = who.id else for i, o in ipairs(who) do l[i] = idof(o, "the other one") end end end
  return C.special(idof(p), how or "", unpack(l)) or false
end)
Pet.rko = function(p, o) return p:special(o, "rko") end
Pet.look_at = M(function(p, to) C.set(idof(p), "facing", (type(to) == "table" and to.x or to) < p.x and -1 or 1) end)
Pet.wear = M(function(p, what) return C.wear(idof(p), need(what, "string", "what to wear"), true) end)
Pet.take_off = M(function(p, what) return C.wear(idof(p), need(what, "string", "what to take off"), false) end)
function Pet.wearing(p, what) return C.wear(idof(p), what) end
function Pet.distance(p, o) local x, y = o.x - p.x, o.y - p.y return (x * x + y * y) ^ 0.5 end
function Pet.is(p, name) return C.who(name) == idof(p) end
Pet.chat = M(function(p, o, lines)
  need(lines, "table", "the conversation"); local t = {}
  for i = 1, 8 do if lines[i] == nil then break end t[i] = tostring(lines[i]) end
  return C.chat(idof(p), idof(o, "the other one"), t)
end)

-- a performance of its own: poses, moving, props
local acts = {}
Pet.act = M(function(p, a)
  if type(a) == "function" then a = { step = a } end
  need(a, "table", "the performance"); local id = idof(p)
  if not C.act(id, "perform") then return false end
  acts[id] = { a = a, t = 0 }
  if a.wrap then C.set(id, "wrap", true) end if a.steady then C.set(id, "steady", true) end
  if a.say then C.say(id, tostring(a.say), a.say_seconds or 3) end
  if a.start then a.start(p) end
  return true
end)
-- the same inside cw.run, and it comes back when the performance is over: true if nothing came in between, nil if they were busy
function Pet.perform(p, a)
  local _, main = co_running(); if main then error("pet:perform only works inside cw.run(function() ... end)", 2) end
  if type(a) == "function" then a = { step = a } end; need(a, "table", "the performance")
  local over, how, b = false, false, {}; for k, v in pairs(a) do b[k] = v end
  b.done = function(q, fine) over, how = true, fine; if a.done then a.done(q, fine) end end
  if not p:act(b) then return nil end
  while not over do co_yield(0.03) end return how
end
function Pet.stop(p) local id = idof(p); if acts[id] then acts[id].over = true return true end return false end
function H.step(id, dt)
  local r = acts[id]; if not r or r.over then return false end
  local a, p = r.a, objects[id]; r.t = r.t + dt
  if r.t >= (tonumber(a.seconds) or 5) then return false end
  local pose, n = a.pose, a.speed and floor(r.t * a.speed) or floor(r.t * 3)
  if a.step then local q, k = a.step(p, r.t); if q == false then return false end if q then pose, n = q, k or n end end
  if pose == "aim" then pose = { arm = 90 + (tonumber(n) or 0), reach = 1.15, back_arm = -20, back_forearm = 40, leg = 14, back_leg = -14 } end     -- the picture is the angle here: 0 ahead, 90 up
  return true, pose or "stand", n
end
function H.over(id) local r = acts[id]; acts[id] = nil; if r and r.a.done then r.a.done(objects[id], (r.t or 0) >= (tonumber(r.a.seconds) or 5)) end end

-- drawing props: only inside draw = function(g, t, pet)
local g = {}
local function color(c)
  if type(c) == "number" then return floor(c) end
  local names = { black = 0x17141c, white = 0xffffff, red = 0xe0344a, orange = 0xf08a24, yellow = 0xffd23c, green = 0x4cb050, blue = 0x3c82e6, purple = 0x9650d2, pink = 0xff78b4, brown = 0x8a5a30, grey = 0x9098a4, gray = 0x9098a4, gold = 0xe8b830, cyan = 0x58c8ff, skyblue = 0x8fd0ff }
  if type(c) == "string" then return names[c] or tonumber((gsub(c, "^#", "")), 16) or 0xffffff end
  return 0xffffff
end
function g.alpha(a) C.alpha(a or 1) end        -- for what is drawn after it, until the next g.alpha
function g.line(x1, y1, x2, y2, c, w) C.draw(1, x1, y1, x2, y2, (w or 2) / 2, color(c)) end
function g.ink(x1, y1, x2, y2, c, w) C.draw(2, x1, y1, x2, y2, (w or 2) / 2, color(c)) end      -- without the dark outline
function g.disc(x, y, r, c) C.draw(1, x, y, x, y, r, color(c)) end
function g.dot(x, y, r, c) C.draw(2, x, y, x, y, r, color(c)) end
function g.box(x, y, w, h, c) C.draw(3, x, y, w, h, 0, color(c)) end
function g.fill(x, y, w, h, c) C.draw(4, x, y, w, h, 0, color(c)) end
function g.text(x, y, s, size, c) C.text(x, y, tostring(s), size or 2, color(c or "white")) end
function g.sprite(s, x, y, size)
  if type(s) ~= "table" or type(rawget(s, 1)) ~= "string" then error("g.sprite wants a sprite made with cw.sprite", 2) end
  size = size or 2
  for i = 1, #s do C.pixels(x, y + (#s - i) * size, s[i], s.pal, size) end
end
function g.bar(x, y, w, part, c, h)                               -- a health bar: part is 0 (empty) to 1 (full)
  h = h or 7; part = part < 0 and 0 or part > 1 and 1 or part
  C.draw(3, x - w / 2, y, w, h, 0, 0x30303a)
  if part > 0 then C.draw(4, x - w / 2, y, w * part, h, 0, color(c or (part > 0.5 and "#54d06a" or part > 0.25 and "yellow" or "red"))) end
end
-- pictures: PNG files of the mod
local images = setmetatable({}, { __mode = "k" })                -- what cw.image gave out: a mod cannot make one up
function cw.image(file, o)
  need(file, "string", "the name of the picture"); o = o or {}; need(o, "table", "the second part")
  local cols, rows = floor(tonumber(o.columns) or 1), floor(tonumber(o.rows) or 1)
  if cols < 1 or cols > 64 or rows < 1 or rows > 64 then error("columns and rows have to be from 1 to 64", 2) end
  local n, w, h = C.image(file); if w < cols or h < rows then error("the picture is too small for that many columns and rows", 2) end
  local im = { width = w / cols, height = h / rows, frames = cols * rows }; images[im] = { n, cols, rows, w / cols, h / rows }; return im
end
local function sized(im, o, what)
  local i = type(im) == "table" and images[im]; if not i then error(what .. " wants a picture made with cw.image", 3) end
  if type(o) ~= "table" then o = { height = o } end
  local w, h = tonumber(o.width), tonumber(o.height); if not w and not h then h = 40 end
  return i, o, w or h * i[4] / i[5], h or w * i[5] / i[4]
end
function g.image(im, x, y, o)
  local i, s, w, h = sized(im, o, "g.image")
  C.picture(i[1], i[2], i[3], floor(tonumber(s.frame) or 0), x, y, w, h, s.angle or 0, s.flip, s.alpha or 1)
end
function Pet.carry(p, im, o)
  local id, place, now_ = idof(p), nil, {}
  local function show()
    local i, s, w, h = sized(im, now_, "pet:carry")
    return C.attach(id, place or 0, i[1], i[2], i[3], floor(tonumber(s.frame) or 0), s.x or 0, s.y or 0, w, h, s.angle or 0, s.flip, s.alpha or 1, s.at or "body")
  end
  for k, v in pairs(o or {}) do now_[k] = v end
  place = show(); if not place then return nil end
  local it = {}
  function it:change(t) if not place then return false end for k, v in pairs(need(t, "table", "the changes")) do now_[k] = v end show() return true end
  function it:remove() if place then C.attach(id, place) place = nil end end
  return it
end
function H.draw(id) local r = acts[id]; if r and r.a.draw then local p = objects[id]; g.hand_x, g.hand_y, g.head_x, g.head_y, g.head_r = C.body(id); r.a.draw(g, r.t, p) end end

function cw.sprite(text, colors)
  need(text, "string", "the picture"); need(colors, "table", "the colours")
  local s, pal = { pal = {} }, nil; pal = s.pal
  for k, v in pairs(colors) do pal[sub(tostring(k), 1, 1)] = color(v) end
  local at = 1; text = text .. "\n"
  for i = 1, #text do if sub(text, i, i) == "\n" then local l = gsub(sub(text, at, i - 1), "[%s]+$", ""); if l ~= "" or #s > 0 then s[#s + 1] = l end at = i + 1 end end
  while #s > 0 and s[#s] == "" do s[#s] = nil end
  local cut = huge                                       -- lines may be indented in the file: the common part goes
  for i = 1, #s do if s[i] ~= "" then local n = 0; while sub(s[i], n + 1, n + 1) == " " do n = n + 1 end if n < cut then cut = n end end end
  for i = 1, #s do s[i] = sub(s[i], cut + 1) end
  if #s == 0 then error("the picture is empty", 2) end
  return s
end

---------------------------------------------------------------- what happens
local platforms = {}   -- cw.platform, by number
local EVENTS = {}; for _, n in ipairs { "tick", "second", "minute", "spawn", "leave", "state", "grab", "drop", "thrown", "land", "window", "die", "revive", "click", "rub", "say", "talk", "option", "stop", "hurt", "knocked_out", "shot", "message" } do EVENTS[n] = {} end
function cw.on(name, f)
  if not EVENTS[name] then error('there is no event "' .. tostring(name) .. '"', 2) end
  need(f, "function", "what to do")
  local l = EVENTS[name]; l[#l + 1] = f; if name == "say" or name == "talk" then C.want(name) end
  return function() for i = 1, #l do if l[i] == f then table.remove(l, i) break end end end
end
local function fire(name, ...) local l, n = EVENTS[name], 0; for i = 1, #l do local f = l[i]; if f then local r = f(...); if r ~= nil then return r end end end end
local hit_by = {}                                          -- who did it, as far as this mod knows
local caught_
function H.event(name, a, b, c)
  if name == "drop" then caught_(a) end
  if name == "land" then local q = platforms[C.standing(a)]; if q and q.on_land then q.on_land(wrap(a), q) end end
  if name == "shot" then fire(name, wrap(a), tonumber(b), hit_by[a]) return end
  if name == "die" then local by = hit_by[a]; hit_by[a] = nil; fire(name, wrap(a), by) return end
  if name == "revive" or name == "leave" then hit_by[a] = nil end
  fire(name, wrap(a), b, c)
end
function H.message(name, text, from) fire("message", name, text, from) end
function cw.send(name, text) return C.send(tostring(name), tostring(text == nil and "" or text)) end
function H.say(id, text) return fire("say", objects[id], text) end
function H.talk(id, text) local r = fire("talk", objects[id], text); if type(r) == "string" or type(r) == "number" then C.say(id, tostring(r), 5) return true end return r and true or false end

---------------------------------------------------------------- time
local jobs, now = {}, 0
local function job(s, f, again) local j = { at = now + s, f = f, again = again }; jobs[#jobs + 1] = j; return function() j.off = true end end
function cw.after(s, f) return job(need(s, "number", "the seconds"), need(f, "function", "what to do")) end
function cw.every(s, f) s = need(s, "number", "the seconds"); if s < 0.03 then s = 0.03 end return job(s, need(f, "function", "what to do"), s) end
local function go(co, ...)
  local ok, s = co_resume(co, ...)
  if not ok then C.failed(co) error(s, 0) end
  if co_status(co) ~= "dead" then job(tonumber(s) or 0, function() go(co) end) end
end
function cw.run(f, ...) go(co_new(need(f, "function", "what to do")), ...) end          -- a little film: inside it cw.wait(seconds) waits
function cw.wait(s) local _, main = co_running(); if main then error("cw.wait only works inside cw.run(function() ... end)", 2) end co_yield(s or 1) end
-- inside cw.run: until f() is true (returns what it returned), or the seconds are over (returns false)
function cw.wait_until(f, seconds)
  local _, main = co_running(); if main then error("cw.wait_until only works inside cw.run(function() ... end)", 2) end
  need(f, "function", "what to wait for"); local till = now + (seconds or 30)
  while true do local r = f(); if r then return r end if now >= till then return false end co_yield(0.05) end
end
function cw.time() return now end
function cw.clock() local y, mo, d, h, mi, s, w = C.clock(); return { year = y, month = mo, day = d, hour = h, minute = mi, second = s, weekday = w } end

local sec, min, last = 0, 0, ""
local things_tick
function H.tick(dt)
  now = now + dt
  if #later > 0 then local l = later; later = {}; for i = 1, #l do l[i]() end end
  for i = #jobs, 1, -1 do
    local j = jobs[i]
    if j and (j.off or now >= j.at) then
      if j.off then table.remove(jobs, i)
      elseif j.again then j.at = now + j.again; j.f()
      else table.remove(jobs, i); j.f() end
    end
  end
  fire("tick", dt)
  things_tick(dt)
  if now >= sec then sec = now + 1; fire("second") end
  if now >= min then if min > 0 then fire("minute") end min = now + 60 end
end

---------------------------------------------------------------- things of their own: bullets, balls, clouds, whatever
local things = {}
local Thing = {}
Thing.__index = Thing
function Thing:remove() if self.id then C.thing(self.id) self.id = nil if self.gone then self:gone() end end end
function Thing:push(vx, vy) self.vx, self.vy = self.vx + (vx or 0), self.vy + (vy or 0) end
function Thing:draw_again() self.fresh = true end
-- o: x, y (on the screen), vx, vy (a second), gravity, bounce, spin, life, reach, image or draw, step, hit, land, gone, wall
cw.thing = function(o)
  need(o, "table", "the thing")
  if C.busy() and not rawget(o, "_ready") then local t = setmetatable(o, Thing); o._ready = true; later[#later + 1] = function() cw.thing(o) end return t end
  local s = tonumber(o.size) or C.size()
  o.vx, o.vy, o.angle, o.t, o.size = o.vx or 0, o.vy or 0, o.angle or 0, 0, s
  need(o.x, "number", "x of the thing") need(o.y, "number", "y of the thing")
  o.id = C.thing(o.reach or 40, s, not not o.behind); if not o.id then return nil end
  if o.click or o.drag then C.tap(o.id, true, not not o.drag) end
  o.fresh = true; things[#things + 1] = setmetatable(o, Thing); return o
end
function H.clicked(id, x, y, b) for i = 1, #things do local o = things[i]; if o.id == id then if o.click and o:click(x * (o.side or 1), y, b == 2 and "right" or "left") == false then o:remove() end return end end end
-- picked up (1), moved (2), let go (3)
local function thing_of(id) for i = 1, #things do if things[i].id == id then return things[i] end end end
local function on_it(o, x, y) local w, h = (o.wide or o.radius or 8) * o.size, (o.high or o.radius or 8) * o.size; return math.abs(x - o.x) <= w and math.abs(y - o.y) <= h end
function H.dragged(id, what, x, y)
  local o = thing_of(id); if not o then return end
  if what < 3 then
    if what == 1 then o.held = true; o.vx, o.vy, o.trail = 0, 0, {}; if o.grab and o:grab() == false then o:remove() return end end
    o.x, o.y = x, y; local tr = o.trail; tr[#tr + 1] = { x, y, o.t }; if #tr > 5 then table.remove(tr, 1) end
    if type(o.drag) == "function" and o:drag(x, y) == false then o:remove() end
    return
  end
  local tr = o.trail or {}; o.held, o.trail = nil, nil; o.x, o.y = x, y
  if o.throw and #tr > 1 and o.t - tr[#tr][3] < 0.1 then local a, b = tr[1], tr[#tr]; local d = b[3] - a[3]; if d > 0 then local k = (o.throw == true and 1 or o.throw) / d; o.vx, o.vy = (b[1] - a[1]) * k, (b[2] - a[2]) * k end end
  local who, best; for _, p in ipairs(C.list(true)) do local px, py = C.get(p, "x"), C.get(p, "y"); local dx, dy = math.abs(px - x), math.abs(py - 55 * o.size - y); if dx < 45 * o.size and dy < 75 * o.size and (not best or dx < best) then who, best = objects[p], dx end end
  local under; for i = #things, 1, -1 do local q = things[i]; if q ~= o and q.id and q.catch and on_it(q, x, y) then under = q break end end
  if o.drop and o:drop(x, y, who, under) == false then o:remove() return end
  if o.id and under and under.id and under:catch(o) == false then under:remove() end
end
-- a pet the user let go of: whatever it was put on hears of it
local function caught(id)
  local x, y = C.get(id, "x"), C.get(id, "y")
  for i = #things, 1, -1 do local q = things[i]
    if q and q.id and q.catch and (on_it(q, x, y - 50 * q.size) or on_it(q, x, y - 10 * q.size)) then if q:catch(objects[id]) == false then q:remove() end return end end
end
caught_ = caught
-- words the user types in the box above a pet
local typing
function H.typed(id, text) local f = typing; typing = nil; if f then f(text, objects[id]) end end
local function input(id, q, f) need(q, "string", "the question") need(f, "function", "what happens with the answer"); if typing then return false end if C.input(id, q) then typing = f return true end return false end
function cw.input(q, f) for _, id in ipairs(C.list(true)) do if input(id, q, f) then return true end end return false end
function Pet.input(p, q, f) return input(idof(p), q, f) end
local function near(o, p) return C.get(p, "x"), C.get(p, "y") - 55 * o.size end          -- the middle of a pet
function things_tick(dt)
  if #things == 0 then return end
  local l, t, r, b = C.screen()
  for i = #things, 1, -1 do
    local o = things[i]
    if o.id then
      o.t = o.t + dt
      if o.held then o.life = (o.life or 10) + dt o.vx, o.vy = 0, 0 elseif o.gravity then o.vy = o.vy + 2600 * o.size * (o.gravity == true and 1 or o.gravity) * dt end
      local ox, oy = o.x, o.y
      o.x, o.y, o.angle = o.x + o.vx * dt, o.y + o.vy * dt, o.angle + (o.spin or 0) * dt
      if o.step and o:step(o.t, dt) == false then o:remove() end
      local rad = (o.radius or 8) * o.size
      local floor_y = b
      if o.windows and o.vy > 0 then for _, w in ipairs(C.windows()) do if o.x > w.left and o.x < w.right and oy + rad <= w.y + 2 and o.y + rad > w.y and w.y < floor_y then floor_y = w.y end end end      -- on top of a window
      if o.id and o.y + rad > floor_y and o.vy > 0 and (o.bounce or o.land) then
        o.y = floor_y - rad
        if o.land and o:land() == false then o:remove() elseif o.bounce then o.vy, o.vx = -o.vy * o.bounce, o.vx * 0.86 if o.vy > -90 * o.size then o.vy = 0 end end
      end
      if o.id and o.bounce and (o.x < l + rad or o.x > r - rad) then o.vx = -o.vx * o.bounce o.x = o.x < l + rad and l + rad or r - rad end
      if o.id and o.hit then
        for _, id in ipairs(C.list(true)) do
          local p = objects[id]
          if p ~= o.from then
            local px, py = near(o, id); local dx, dy = o.x - ox, o.y - oy; local k = dx * dx + dy * dy     -- the way it came, so nothing fast flies through
            k = k > 0 and ((px - ox) * dx + (py - oy) * dy) / k or 0; k = k < 0 and 0 or k > 1 and 1 or k
            local ax, ay = (ox + dx * k - px) / (30 * o.size + rad), (oy + dy * k - py) / (55 * o.size + rad)
            if ax * ax + ay * ay < 1 then if o:hit(p) ~= true then o:remove() end break end
          end
        end
      end
      if o.id and o.touch then for _, q in ipairs(things) do if q ~= o and q.id and q.solid ~= false then local dx, dy = q.x - o.x, q.y - o.y; local far = rad + (q.radius or 8) * q.size; if dx * dx + dy * dy < far * far and o:touch(q) == false then o:remove() break end end end end
      if o.id and (o.t >= (o.life or 10) or not o.stays and (o.x < l - 600 or o.x > r + 600 or o.y > b + 600 or o.y < t - 3000)) then o:remove() end
    end
    if not o.id then table.remove(things, i)
    else
      local painter
      if o.draw then painter = function() o.draw(g, o.t, o) end
      elseif o.image and (o.fresh or o.spin or o.frames_a_second or o.angle ~= o.shown) then
        painter = function() g.image(o.image, 0, 0, { width = o.width, height = o.height or not o.width and 40 or nil, angle = o.angle, flip = o.flip, frame = o.frames_a_second and floor(o.t * o.frames_a_second) or o.frame }) end
      end
      if o.quiet and not o.fresh and o.turn == o.turned and o.side == o.sided then painter = nil end      -- (looks as it did)
      o.fresh, o.shown, o.turned, o.sided = false, o.angle, o.turn, o.side
      C.thing(o.id, o.x, o.y, o.side or 1, o.alpha or 1, painter, o.turn or 0, o.hand)
    end
  end
end
-- sparks, smoke, confetti: many little dots in one window
function cw.burst(x, y, o)
  o = o or {}; local n, dots, life = o.count or 14, {}, o.life or 0.8
  if n > 60 then n = 60 end
  local cs = type(o.colors) == "table" and o.colors or { o.color or "yellow" }
  for i = 1, n do local w, v = (o.angle and (math.random() - 0.5) * (o.spread or 60) + o.angle or math.random() * 360) * 0.0174533, (0.35 + 0.65 * math.random()) * (o.speed or 160)
    dots[i] = { math.cos(w) * v, math.sin(w) * v, (o.dot or 4) * (0.6 + math.random() * 0.8), color(cs[i % #cs + 1]), 0.6 + math.random() * 0.4 } end
  local fall = (o.gravity or 0) * 600
  return cw.thing{ x = x, y = y, vx = o.vx, vy = o.vy, life = life, reach = math.min(320, (o.speed or 160) * life + 20), stays = true, draw = function(_, t)
    for i = 1, n do local d = dots[i]; local k = t / (life * d[5]); if k < 1 then local e = life * d[5] * (1 - (1 - k) * (1 - k)) * 0.6; C.draw(2, d[1] * e, d[2] * e - fall * t * t / 2, d[1] * e, d[2] * e - fall * t * t / 2, d[3] * (1 - k * k), d[4]) end end
  end }
end
-- boom: fire, smoke, a flash, and everybody close by is thrown
function cw.explode(x, y, o)
  o = o or {}; local size, power, puffs = o.size or 100, o.power or 1, {}
  for i = 1, 16 do local w, v = math.random() * 6.283, math.random(); puffs[i] = { math.cos(w) * v, math.sin(w) * v, 0.5 + math.random() * 0.5, math.random() * 0.25 } end
  cw.thing{ x = x, y = y, life = 1.1, reach = math.min(320, size * 1.7), stays = true, draw = function(_, t)
    for i = 1, 16 do local p = puffs[i]; local k = (t - p[4]) / 0.85
      if k > 0 and k < 1 then local far = size * (0.35 + 0.75 * k); local c = k < 0.16 and 0xfff6c0 or k < 0.34 and 0xffc040 or k < 0.55 and 0xf07020 or 0x4a4650
        C.draw(2, p[1] * far, p[2] * far + size * 0.4 * k * k, p[1] * far, p[2] * far + size * 0.4 * k * k, size * 0.42 * p[3] * (k < 0.3 and 0.4 + 2 * k or 1.43 * (1 - k)), c) end end
    if t < 0.1 then C.draw(2, 0, 0, 0, 0, size * 0.8, 0xffffff) end
  end }
  if o.sound ~= false then C.sound(type(o.sound) == "string" and o.sound or "shotgun") end
  if power > 0 then
    local s = C.size(); local far = size * 2.2 * s
    for _, id in ipairs(C.list(true)) do local p = objects[id]
      if p ~= o.except and not (acts[id] and acts[id].a.steady) then local px, py = C.get(id, "x"), C.get(id, "y") - 55 * s; local dx, dy = px - x, py - y; local d = (dx * dx + dy * dy) ^ 0.5
        if d < far then local k = (1 - d / far) * 0.7 + 0.3; local side = dx == 0 and (math.random(2) == 1 and 1 or -1) or dx > 0 and 1 or -1
          if o.damage then p:hurt(o.damage * k) end
          C.act(id, "throw", side * 1500 * power * k, 1700 * power * k) end end
    end
  end
end
cw.explode = M(cw.explode)
-- a ray of light from one place on the screen to another: { color, core, width, life }
cw.beam = M(function(x1, y1, x2, y2, o)
  o = o or {}; for _, v in ipairs { x1, y1, x2, y2 } do need(v, "number", "each end of the beam") end
  local s = o.size or C.size(); local dx, dy = x2 - x1, y2 - y1; local far = (dx * dx + dy * dy) ^ 0.5; local w, life = o.width or 7, o.life or 0.35
  local n = floor(far / (520 * s)) + 1; if n > 12 then n = 12 end
  local hx, hy = dx / n / 2 / s, -dy / n / 2 / s; local reach = (hx * hx + hy * hy) ^ 0.5 + w + 4; if reach > 320 then reach = 320 end      -- (one picture is not big enough for all of it)
  local c, core = o.color or "red", o.core or "white"
  for i = 1, n do
    cw.thing{ x = x1 + dx * (i - 0.5) / n, y = y1 + dy * (i - 0.5) / n, size = s, life = life, reach = reach, stays = true, solid = false, quiet = true,
      step = function(it, t) local k = t > life * 0.75 and 0.35 or t > life * 0.5 and 0.7 or 1; if k ~= it.k then it.k = k it.fresh = true end end,
      draw = function(q, _, it) local k = w * (it.k or 1); q.ink(-hx, -hy, hx, hy, c, k) q.ink(-hx, -hy, hx, hy, core, k * 0.4) end }
  end
  return true
end)
-- buttons to click: under the text, next to each other. f gets the text of the one, or nil after the seconds. follow: the pet it stays above
local function ask(x, y, question, answers, f, o, follow)
  need(question, "string", "the question"); need(answers, "table", "the answers"); need(f, "function", "what to do with the answer"); o = o or {}
  local b, w, total = {}, 0, -8
  for i = 1, 6 do if answers[i] == nil then break end local t = tostring(answers[i]); local bw = #t * 6 + 16; b[i] = { t = t, w = bw }; total = total + bw + 8 end
  if #b == 0 then error("there has to be an answer", 3) end
  w = math.max(total, #question * 6 + 4) + 20; local at = -total / 2; for i = 1, #b do b[i].x = at; at = at + b[i].w + 8 end
  local said = false; local s = o.size or C.size()
  if s < 0.8 then s = 0.8 end      -- (has to be readable)
  return cw.thing{ x = x, y = y, size = s, life = o.seconds or 20, reach = math.min(320, w / 2 + 6), stays = true, solid = false, quiet = true,
    step = function(it) if follow then if not follow.out then return false end it.x, it.y = follow.head_x, follow.head_y - 62 * follow.size end end,
    draw = function(q)
      q.box(-w / 2, -24, w, 48, o.color or "#fffaf0") q.text(0, 13, question, 1.5, "#2a2433")
      for i = 1, #b do q.box(b[i].x, -18, b[i].w, 19, o.button or "#5a7cf0") q.text(b[i].x + b[i].w / 2, -8.5, b[i].t, 1.5, "white") end
    end,
    click = function(it, cx, cy) if cy > 2 or cy < -19 then return end for i = 1, #b do if cx >= b[i].x and cx <= b[i].x + b[i].w then said = true it:remove() f(answers[i], i) return end end end,
    gone = function() if not said then said = true f(nil) end end }
end
function cw.ask(question, answers, f, o) o = o or {}; local l, t, r, d = C.screen(); return ask(o.x or (l + r) / 2, o.y or t + (d - t) * 0.4, question, answers, f, o) end
function Pet.ask(p, question, answers, f, o) idof(p); if not p.out or p.dead then return nil end return ask(p.head_x, p.head_y - 62 * p.size, question, answers, f, o, p) end
function cw.sound(name, volume) return C.sound(need(name, "string", "the sound"), volume) end
function cw.shake(pixels, seconds) C.shake(pixels or 8, seconds or 0.3) end
function cw.shake_stop() C.shake(0, 0) end
-- characters a mod brings along
function cw.has_character(name) return C.who(need(name, "string", "the name")) ~= nil end
function cw.import_character(file)
  local name, had = C.character(need(file, "string", "the file"))
  return name, not had
end
local asking = {}
-- asks first; then(name) once they are in the list. false when they are there already
function cw.unlock_character(file, after)
  local name, had = C.character(need(file, "string", "the file"), true)
  if had then return false, name end
  if not asking[file] then
    asking[file] = cw.ask("Unlock " .. name .. "?", { "Unlock", "Not now" }, function(a)
      asking[file] = nil
      if a == "Unlock" then C.character(file) if after then after(name) end end
    end, { seconds = 60 })
  end
  return true, name
end
-- a sprite pack: cw.skin("Kai", "kai.clockchar"); cw.skin("Kai") puts the own look back
function cw.skin(who, file)
  local id = type(who) == "table" and who.id or C.who(need(who, "string", "whose look"))
  if not id then error('there is nobody called "' .. tostring(who) .. '"', 2) end
  return C.skin(id, file)
end
local loops, levels = {}, {}
function cw.volume(name, v) need(name, "string", "the sound") levels[name] = v C.volume(name, v) end
function cw.sound_stop(name)
  for n, off in pairs(loops) do if not name or n == name then off(); loops[n] = nil end end
  C.quiet(name)
end
-- over and over until cw.sound_stop(name) or what it returns is called
function cw.loop(name, volume, seconds)
  if volume and volume > 1 then volume, seconds = nil, volume end     -- cw.loop(name, seconds), as in 4.2
  cw.sound_stop(need(name, "string", "the sound"))
  levels[name] = volume or 1
  local _, long = cw.sound(name, levels[name])
  long = seconds or (long and long > 0.05 and long) or 1
  loops[name] = cw.every(long, function() cw.sound(name, levels[name]) end)
  return function() cw.sound_stop(name) end
end
-- everybody else on the screen who is alive, the nearest first
function Pet.others(p, max)
  local l = {}
  for _, o in ipairs(cw.pets()) do if o.id ~= p.id and not o.dead and (not max or p:distance(o) <= max) then l[#l + 1] = o end end
  table.sort(l, function(a, b) return p:distance(a) < p:distance(b) end)
  return l
end
function Pet.nearest(p, max) return p:others(max)[1] end
function Pet.freeze(p, seconds) return p:act{ seconds = seconds or 2, steady = true } end

-- health: only there once a mod hurts somebody. Everybody has 100
local health, bars = {}, {}
local function show_bar(p)
  local id = p.id; if bars[id] and bars[id].id then bars[id].t = 0 return end
  bars[id] = cw.thing{ x = p.x, y = p.y, life = 2.5, reach = 34, stays = true, step = function(o) if not p.out then return false end o.x, o.y = p.head_x, p.head_y - 48 * o.size end,
    draw = function(q) q.bar(0, -3, 54, (health[id] or 100) / 100) end }
end
Pet.hurt = M(function(p, n)
  local id = idof(p); if not p.out or p.dead then return 0 end
  local h = (health[id] or 100) - need(n, "number", "how much"); h = h < 0 and 0 or h > 100 and 100 or h; health[id] = h; show_bar(p)
  if n > 0 then fire("hurt", p, n) end
  if h == 0 then health[id] = nil; C.act(id, "ragdoll"); fire("knocked_out", p) end
  return h
end)
Pet.heal = function(p, n) return p:hurt(-(n or 100)) end
Pet.health = function(p) return health[idof(p)] or 100 end

---------------------------------------------------------------- the real thing: wounds, blood, dying, weapons in their hands
-- grip: where the hand is on it, muzzle: how far the end is from there, dmg of 100
local WEAPON = {
  pistol = { n = 0, dmg = 25, every = 0.5, tip = 21, up = 5, speed = 2600, draw = function(q) q.box(-3, 1, 23, 7, "#3a404c") q.box(-4, -8, 7, 11, "#6b4a2e") q.fill(0, 5, 18, 1.6, "#aab4c4") q.ink(5, 0, 8, -1, "#17141c", 1.6) end },
  shotgun = { n = 1, dmg = 50, every = 1.1, tip = 40, up = 5, speed = 2400, pellets = 5, draw = function(q) q.box(-18, -3, 17, 8, "#7a4a28") q.box(-2, 2, 42, 5, "#3a404c") q.box(12, -2, 15, 5, "#8a5a30") q.fill(2, 5, 36, 1.4, "#aab4c4") end },
  ["machine gun"] = { n = 2, dmg = 8.5, every = 0.11, tip = 36, up = 5, speed = 2800, draw = function(q) q.box(-16, 0, 14, 7, "#50565f") q.box(-3, 0, 26, 8, "#3a404c") q.box(22, 3, 14, 3.4, "#50565f") q.box(6, -12, 6, 13, "#2a2e38") q.box(-3, -8, 6, 9, "#50565f") end },
  knife = { n = 3, dmg = 15, every = 0.6, tip = 24, up = 0, draw = function(q) q.box(-6, -2.5, 10, 5, "#6b4a2e") q.line(6, 0, 22, 0.8, "#d8e0ea", 5) q.ink(7, 1.4, 21, 1.6, "white", 1.4) end },
}
local function weapon(name, level) return WEAPON[name] or error('there is no weapon "' .. tostring(name) .. '" (pistol, shotgun, machine gun, knife)', level + 1) end
local function side_of(p, o) local f = o.from; if type(f) == "table" then f = f.x end; if type(f) == "number" then return f < p.x and -1 or 1 end return 0 end
-- hit for real: { weapon, damage (of 100), x, y (where), from (a pet or x), stand = true (does not fall over from it) }
Pet.shot = M(function(p, o)
  o = o or {}; need(o, "table", "about the shot"); local id = idof(p); local w = weapon(o.weapon or "pistol", 2)
  local s = p.size; if not p.out then return false end
  if type(o.from) == "table" and rawget(o.from, "id") then hit_by[id] = o.from end
  return C.shot(id, w.n, tonumber(o.damage) or -1, o.x or p.x, o.y or p.y - (45 + math.random() * 25) * s, side_of(p, o), o.stand) or false
end)
Pet.kill = M(function(p, by) hit_by[idof(p)] = type(by) == "table" and by or nil; return C.act(idof(p), "kill") end)
Pet.damage = M(function(p, n, by) if type(by) == "table" then hit_by[idof(p)] = by end return C.act(idof(p), "damage", need(n, "number", "how much")) end)
Pet.push = M(function(p, right, up) return C.act(idof(p), "push", right or 0, up or 0) end)
local function blood(id, x, y, o) local a = o.angle and o.angle * 0.0174533; return C.blood(id, x, y, a and math.cos(a) or 0, a and -math.sin(a) or -1, o.count or 16, o.power or 1, o.oil) or false end
Pet.bleed = M(function(p, o) if type(o) == "number" then o = { count = o } end o = o or {}; if not p.out then return false end return blood(idof(p), o.x or p.x, o.y or p.y - 55 * p.size, o) end)
cw.blood = M(function(x, y, o) if type(o) == "number" then o = { count = o } end return blood(-1, need(x, "number", "x"), need(y, "number", "y"), o or {}) end)
cw.clean = M(function() C.blood() end)

-- something in the hand on the side they look to. It goes wherever the hand goes: walking, aiming, tumbling about
local held = {}
local Held = {}; Held.__index = Held
function Held:remove() if self.thing then local q = self.thing; self.thing = nil; if held[self.pet.id] == self then held[self.pet.id] = nil end q:remove() end end
function Held:change(t) for k, v in pairs(need(t, "table", "the changes")) do self[k] = v end if self.thing then self.thing.fresh = true end end
function Held:tip()                                              -- where its end is on the screen, and which way it points (degrees, 0 ahead, 90 up)
  local p = self.pet; local a, s, f = (p.hand_angle + (self.angle or 0)) * 0.0174533, p.size * (self.size or 1), p.facing
  local tx, ty = self.reach_out or 20, self.up or 0; local c, n = math.cos(a), math.sin(a)
  return p.hand_x + f * (tx * c - ty * n) * s, p.hand_y - (tx * n + ty * c) * s, p.hand_angle + (self.angle or 0)
end
function Held:drop()                                             -- lets go of it: it falls down and lies there for a while
  local q, p = self.thing, self.pet; if not q then return end
  if held[p.id] == self then held[p.id] = nil end; self.thing = nil; q.hand = nil
  q.step, q.gravity, q.bounce, q.windows, q.life, q.t, q.radius, q.quiet = nil, 1, 0.3, true, 8, 0, 5, true
  q.vx, q.vy = p.facing * (60 + math.random() * 160), -260
  local a, lies = q.turn or 0, false; q.land = function(o) if o.vy < 520 or o.t > 2 then lies = true a = 0 o.vx = 0 end end
  q.step = function(o) if not lies then a = a + 14 end o.turn = a; if o.t > 7 then o.alpha = 8 - o.t end end
end
Pet.hold = M(function(p, what, o)
  local id, w = idof(p), nil; o = o or {}; need(o, "table", "the second part")
  if what == nil and held[id] then held[id]:remove() end
  if what == nil or not p.out or p.dead then return nil end
  local h = setmetatable({ pet = p, weapon = nil }, Held); for k, v in pairs(o) do h[k] = v end
  local paint
  if type(what) == "string" then w = weapon(what, 2); h.weapon, paint = what, w.draw; h.reach_out, h.up = h.reach_out or w.tip, h.up or w.up
  elseif type(what) == "function" then paint = function(q, t) what(q, t, p) end
  elseif images[what] then paint = function(q) q.image(what, h.x or 0, h.y or 0, h) end
  elseif type(what) == "table" and type(rawget(what, 1)) == "string" then paint = function(q) q.sprite(what, h.x or 0, (h.y or 0) - #what * (h.pixel or 2) / 2, h.pixel or 2) end
  else error("pet:hold wants a weapon's name, a cw.sprite, a cw.image or a function that draws", 2) end
  if held[id] then held[id]:remove() end
  h.thing = cw.thing{
    x = p.hand_x, y = p.hand_y, life = huge, stays = true, solid = false, hand = id, reach = h.reach or 60, size = p.size * (h.size or 1), quiet = type(what) ~= "function",
    step = function(q)
      if not p.out then h:remove() return end
      if p.dead and h.drops ~= false then h:drop() return end
      if p.held and h.hide_when_held then q.alpha = 0 else q.alpha = p.hidden and 0 or 1 end
      q.kick = math.max(0, (q.kick or 0) - 1.4)
      local a = p.hand_angle; local f = p.facing; local s = p.size
      q.side, q.turn = f, floor((a + (h.angle or 0) + q.kick * 2.4) / 3 + 0.5) * 3
      q.x, q.y = p.hand_x - f * math.cos(a * 0.0174533) * q.kick * s, p.hand_y + math.sin(a * 0.0174533) * q.kick * s
    end,
    draw = function(q, t) paint(q, t) end,
  }
  if not h.thing then return nil end
  held[id] = h; return h
end)
function Pet.holding(p) return held[idof(p)] end

-- a ray from their head (or from = "hand") at a pet, a place or straight ahead: { color, core, width, life, damage, knock (0: nobody falls), through, hit, sound }
Pet.beam = M(function(p, at, o)
  if type(at) == "table" and o == nil and not rawget(at, "id") and at.x == nil then at, o = nil, at end
  o = o or {}; idof(p); if not p.out or p.dead then return false end
  local s = p.size; local x, y = p.head_x, p.head_y; if o.from == "hand" then x, y = p.hand_x, p.hand_y elseif type(o.from) == "table" then x, y = o.from.x, o.from.y end
  local tx, ty; local target = type(at) == "table" and rawget(at, "id") and at or nil
  if target then if not at.out or at == p then return false end tx, ty = at.x, at.y - (at.dead and 12 or 58) * at.size elseif type(at) == "table" then tx, ty = at.x, at.y else tx, ty = x + p.facing * 3000, y end
  if tx ~= x and o.turn ~= false then p:look_at(tx) end
  local got = {}
  if target and not o.stops then got[1] = target else local who, wx, wy = cw.ray(x, y, tx, ty, p); if who then got[1] = who if not o.through then tx, ty = wx, wy end end end
  if o.through then got = {}; for _, q in ipairs(cw.pets()) do if q ~= p then local dx, dy = tx - x, ty - y; local k = dx * dx + dy * dy; local px, py = q.x, q.y - 55 * q.size; local u = k > 0 and ((px - x) * dx + (py - y) * dy) / k or 0; if u > 0 and u < 1 then local ax, ay = (x + dx * u - px) / (26 * q.size), (y + dy * u - py) / (55 * q.size); if ax * ax + ay * ay < 1 then got[#got + 1] = q end end end end end
  cw.beam(x, y, tx, ty, { color = o.color, core = o.core, width = o.width, life = o.life, size = s })
  if o.sound ~= false then C.sound(type(o.sound) == "string" and o.sound or "laser") end
  for _, q in ipairs(got) do
    if not (o.hit and o.hit(q) == false) then
      if o.damage and o.damage > 0 then q:shot{ weapon = "pistol", damage = o.damage, from = p, stand = o.knock == 0 } end
      local k = o.knock or 1; if k > 0 and not q.dead then q:push((q.x < p.x and -1 or 1) * 900 * k * s, 700 * k * s) end
    end
  end
  return true, got[1]
end)
do local eyes = Pet.laser; Pet.laser = function(p, o, how) if how == nil then return eyes(p, o) end return p:beam(o, how) end end

-- one shot from what they hold (or from the bare hand), at a pet, at { x =, y = } or just where it points
Pet.fire = M(function(p, at, o)
  o = o or {}; idof(p); if not p.out or p.dead then return false end
  local h = held[p.id]; local name = o.weapon or h and h.weapon or "pistol"; local w, s = weapon(name, 2), p.size
  local x, y, a
  if h then x, y, a = h:tip() else x, y, a = p.hand_x, p.hand_y, p.hand_angle end
  if name == "knife" then
    if o.sound ~= false then C.sound("knife") end
    if type(at) == "table" and at.id and p:distance(at) < 110 * s then return at:shot{ weapon = name, damage = o.damage, from = p, stand = o.stand } end
    return false
  end
  local dx, dy = p.facing * math.cos(a * 0.0174533), -math.sin(a * 0.0174533)
  if type(at) == "table" then local tx, ty = at.x, at.y; if at.id then ty = ty - (at.dead and 12 or 58) * at.size end dx, dy = tx - x, ty - y; local d = (dx * dx + dy * dy) ^ 0.5; if d < 1 then dx, dy, d = p.facing, 0, 1 end dx, dy = dx / d, dy / d end
  local n, dmg, v = o.pellets or w.pellets or 1, tonumber(o.damage) or w.dmg, (o.speed or w.speed) * s
  for i = 1, n do
    local q = ((math.random() - 0.5) * (o.spread or (n > 1 and 14 or 3))) * 0.0174533; local c, z = math.cos(q), math.sin(q); local ex, ey = dx * c - dy * z, dx * z + dy * c
    cw.thing{ x = x, y = y, vx = ex * v, vy = ey * v, size = s, life = 1.6, radius = 3, reach = 34, from = p, solid = o.solid, gravity = o.gravity, windows = true,
      draw = o.draw or function(k) k.ink(-ex * 26, ey * 26, 0, 0, o.color or "#ffcf50", 3.4) k.ink(-ex * 12, ey * 12, 0, 0, "#fffbe0", 2) end,
      hit = function(it, who)
        if o.hit then local r = o.hit(it, who); if r ~= nil then return r end end
        who:shot{ weapon = name, damage = dmg / n, x = it.x - ex * 8 * s, y = who.dead and it.y or math.max(who.y - 105 * s, math.min(who.y - 8 * s, it.y)), from = p, stand = o.stand }
      end,
      land = function(it) cw.burst(it.x, it.y, { count = 5, speed = 120, life = 0.25, colors = { "#fff6c0", "#ffd040" }, dot = 2 }) return false end }
  end
  if o.flash ~= false then cw.thing{ x = x + dx * 8 * s, y = y + dy * 8 * s, size = s, life = 0.07, reach = 24, stays = true, solid = false, draw = function(k) k.dot(0, 0, 11, "#ffb428") k.dot(0, 0, 6, "#fff8d8") end } end
  if h and h.thing then h.thing.kick = 7 end
  if o.sound ~= false then C.sound(type(o.sound) == "string" and o.sound or name) end
  return true
end)
-- faces somebody, points the arm at them and fires: { shots, every, damage, spread, stand, say, aim (seconds before the first), done }
Pet.shoot_at = M(function(p, who, o)
  o = o or {}; idof(p); idof(who, "the other one"); local h = held[p.id]; local w = weapon(o.weapon or h and h.weapon or "pistol", 2)
  local every, aim, shots, fired = o.every or w.every, o.aim or 0.45, o.shots or 1, 0; if every < 0.06 then every = 0.06 end
  local near_ = w.n == 3
  return p:act{ seconds = aim + every * shots + 0.5 + (near_ and 4 or 0), say = o.say, steady = o.steady,
    step = function(q, t)
      if not who.out or who.held or (who.dead and not o.corpses) then return false end
      local dx, dy = who.x - q.x, (who.y - (who.dead and 12 or 58) * who.size) - (q.y - 66 * q.size); if math.abs(dx) > 6 then q.facing = dx < 0 and -1 or 1 end
      if near_ and math.abs(dx) > 62 * q.size and fired == 0 then local was = q.x; q.x = q.x + q.facing * 9 * q.size; if q.x == was then return false end aim = t + 0.12 return "run", floor(t * 14) end
      if fired < shots and t >= aim + fired * every then fired = fired + 1; q:fire(who, o) end
      if fired >= shots and t > aim + every * (shots - 1) + 0.35 then return false end
      local a = math.deg(math.atan(-dy, math.abs(dx))); if near_ then a = t - (aim + (fired - 1) * every) < 0.15 and fired > 0 and 5 or 60 end
      return "aim", a
    end, done = o.done }
end)

---------------------------------------------------------------- the world
-- who is there: around a place, nearest first; or in the way of a line (a pet, and where it hits)
function cw.near(x, y, far, except)
  local r = {}; for _, id in ipairs(C.list(true)) do local p = objects[id]; if p ~= except then local dx, dy = p.x - x, p.y - 55 * p.size - y; local d = (dx * dx + dy * dy) ^ 0.5; if d <= (far or 200) then r[#r + 1] = { p, d } end end end
  sort(r, function(a, b) return a[2] < b[2] end); for i = 1, #r do r[i] = r[i][1] end return r
end
function cw.ray(x1, y1, x2, y2, except)
  local best, at; local dx, dy = x2 - x1, y2 - y1; local k = dx * dx + dy * dy; if k == 0 then return nil end
  for _, id in ipairs(C.list(true)) do local p = objects[id]; if p ~= except then
    local px, py, s = p.x, p.y - 55 * p.size, p.size; local u = ((px - x1) * dx + (py - y1) * dy) / k; u = u < 0 and 0 or u > 1 and 1 or u
    local ax, ay = (x1 + dx * u - px) / (26 * s), (y1 + dy * u - py) / (55 * s); if ax * ax + ay * ay < 1 and (not at or u < at) then best, at = p, u end end end
  if best then return best, x1 + dx * at, y1 + dy * at end
end
function cw.pet(name) if type(name) == "table" then return name end local id = C.who(need(name, "string", "the name")); return id and objects[id] or nil end
function cw.pets() local r = {}; for i, id in ipairs(C.list(true)) do r[i] = objects[id] end return r end
function cw.everyone() local r = {}; for i, id in ipairs(C.list(false)) do r[i] = objects[id] end return r end
function cw.random_pet() local l = C.list(true); return #l > 0 and objects[l[math.random(#l)]] or nil end
cw.spawn = M(function(name) local p = cw.pet(name); return p and C.act(p.id, "spawn") and p or nil end)
function Pet.spawn(p) return cw.spawn(p) end
function cw.screen() local l, t, r, b = C.screen(); return { left = l, top = t, right = r, bottom = b, width = r - l, height = b - t } end
function cw.mouse() return C.mouse() end
function cw.keys() if not C.keys then return {} end return C.keys() end
-- how many sounds the engine can play at once (an older engine plays one)
function cw.channels() if not C.channels then return 1 end return tonumber(C.channels()) or 1 end
function cw.windows() local l = C.windows(); return l end
-- platforms of a mod's own: only their top is solid (one way), so they can be jumped up through
local Platform = {}; Platform.__index = Platform
function Platform:rotate(degrees) self.angle = degrees or 0; return self:move() end
function Platform:move(x, y, width, height)
  if not platforms[self.id] then return false end
  self.x, self.y, self.width, self.height = x or self.x, y or self.y, width or self.width, height or self.height
  return C.platform(self.id, self.x, self.y, self.width, self.height, self.angle) ~= nil
end
function Platform:remove() if platforms[self.id] == self then platforms[self.id] = nil; C.platform(self.id) end end
function Platform:holds(p) return platforms[self.id] == self and C.standing(idof(p)) == self.id end
function cw.platform(o)
  need(o, "table", "where and how big")
  local q = setmetatable({ x = o.x or o[1], y = o.y or o[2], width = o.width or o[3] or 200, height = o.height or o[4] or 20, on_land = o.on_land, angle = o.angle or 0 }, Platform)
  need(q.x, "number", "x"); need(q.y, "number", "y")
  q.id = C.platform(0, q.x, q.y, q.width, q.height, q.angle)
  if not q.id then return nil end
  platforms[q.id] = q; return q
end
local PARTS = { "head", "neck", "hips", "back_elbow", "back_hand", "elbow", "hand", "back_knee", "back_foot", "knee", "foot" }
function Pet.parts(p)
  local v = { C.parts(idof(p)) }
  if #v == 0 then return nil end
  local names = #v == 4 and { "head", "feet" } or PARTS
  local t = {}; for i, n in ipairs(names) do t[n] = { x = v[i * 2 - 1], y = v[i * 2] } end
  return t
end
function cw.gravity(x) if x == nil then return C.world("gravity") end C.world("gravity", x) end
function cw.bounce(x) if x == nil then return C.world("bounce") end C.world("bounce", x) end
function cw.speed(x) if x == nil then return C.world("speed") end C.world("speed", x) end
function cw.notify(title, text) return C.notify(tostring(title), tostring(text or "")) end
function cw.log(...) local t = pack(...); for i = 1, t.n do t[i] = tostring(t[i]) end C.log(concat(t, " ")) end
print = cw.log
cw.version, cw.api = C.version(), 7

---------------------------------------------------------------- menu lines and AI tools
local menus, tools = {}, {}
-- o: { group = "a sub-menu", only = a pet or its name } and so on
function cw.menu(label, f, o)
  need(f, "function", "what to do"); o = o or {}; need(o, "table", "the third part"); label = tostring(label)
  local only = o.only; if only ~= nil then local p = cw.pet(only); if not p then error('there is nobody called "' .. tostring(only) .. '"', 2) end only = p.id end
  local group = o.group and tostring(o.group) or nil
  local n = C.menu(nil, label, o.checked and true or false, group, only); if not n then error("too many menu lines", 2) end
  menus[n] = f; local it, on = { }, o.checked and true or false
  function it:label(t) label = tostring(t); C.menu(n, label, on, group, only) end
  function it:check(v) on = v and true or false; C.menu(n, label, on, group, only) end
  function it:checked() return on end
  function it:remove() menus[n] = nil; C.menu(n) end
  return it
end
function H.menu(n, who) if menus[n] then menus[n](wrap(who)) end end
function cw.tool(t)
  need(t, "table", "the tool"); need(t.name, "string", "its name"); need(t.about, "string", "about"); need(t.run, "function", "run")
  if not C.tool(t.name, t.about) then error("too many tools, or a name that is not only letters, digits and _", 2) end
  tools[t.name] = t.run
end
function H.tool(name, who, text) if tools[name] then tools[name](wrap(who), text) end end

---------------------------------------------------------------- about the mod, its settings, what it remembers
local info, opts, values = {}, {}, {}
function cw.mod(t) need(t, "table", "about the mod"); for _, k in ipairs { "name", "about", "author", "version" } do if t[k] ~= nil then info[k] = tostring(t[k]) end end if t.name ~= nil then C.named(info.name) end end
cw.opt = setmetatable({}, { __index = function(_, k) return values[k] end, __newindex = function() error("settings are changed by the user", 2) end, __metatable = false })
local function fit(o, v)
  if o.kind == "switch" then return v == true or v == 1 end
  if o.kind == "number" then v = tonumber(v) or o.default; if v ~= v then v = o.default end if v < o.min then v = o.min elseif v > o.max then v = o.max end return v end
  if o.kind == "choice" then for _, c in ipairs(o.choices) do if c == v then return v end end return o.default end
  return sub(tostring(v), 1, 300)
end
local kept, store = {}, {}
function cw.option(o)
  need(o, "table", "the setting"); local id = need(o.id, "string", "its id"); local d = o.default
  if #opts >= 20 then error("too many settings", 2) end
  local n = { id = id, name = tostring(o.name or id), about = tostring(o.about or ""), default = d }
  if o.choices then n.kind = "choice"; n.choices = {}; for i, c in ipairs(o.choices) do if i > 30 then break end n.choices[i] = tostring(c) end n.default = tostring(d or n.choices[1])
  elseif type(d) == "boolean" then n.kind = "switch"
  elseif type(d) == "number" then n.kind = "number"; n.min = tonumber(o.min) or 0; n.max = tonumber(o.max) or 100; n.step = tonumber(o.step) or 1
  else n.kind = "text"; n.default = tostring(d or "") end
  opts[#opts + 1] = n
  if kept[id] ~= nil then values[id] = fit(n, kept[id]) else values[id] = n.default end
  return function() return values[id] end
end
function H.set(id, v)
  for _, o in ipairs(opts) do if o.id == id then
    if o.kind == "switch" then v = v == "1" end
    v = fit(o, v); values[id] = v; kept[id] = v; fire("option", id, v); return
  end end
end
local function J(s) return C.json(tostring(s)) end
local function N(v) if v ~= v or v == huge or v == -huge then return "0" end return fmt("%.10g", v) end
function H.json()
  local t = { '"name":', J(info.name or C.id()), ',"about":', J(info.about or ""), ',"author":', J(info.author or ""), ',"version":', J(info.version or ""), ',"opts":[' }
  for i, o in ipairs(opts) do
    local v = values[o.id]
    t[#t + 1] = (i > 1 and "," or "") .. '{"id":' .. J(o.id) .. ',"name":' .. J(o.name) .. ',"about":' .. J(o.about) .. ',"kind":"' .. o.kind .. '"'
    if o.kind == "number" then t[#t + 1] = ',"min":' .. N(o.min) .. ',"max":' .. N(o.max) .. ',"step":' .. N(o.step) .. ',"value":' .. N(v)
    elseif o.kind == "switch" then t[#t + 1] = ',"value":' .. (v and "true" or "false")
    else t[#t + 1] = ',"value":' .. J(v) end
    if o.choices then local c = {}; for k, x in ipairs(o.choices) do c[k] = J(x) end t[#t + 1] = ',"choices":[' .. concat(c, ",") .. "]" end
    t[#t + 1] = "}"
  end
  t[#t + 1] = "]"; return concat(t)
end
local function dump(v, depth)
  local t = type(v)
  if t == "string" then return fmt("%q", v) elseif t == "number" then return v ~= v and "0" or v == huge and "1e999" or v == -huge and "-1e999" or fmt("%q", v) elseif t == "boolean" then return tostring(v)
  elseif t ~= "table" then return nil end
  if depth > 12 then error("cw.store goes too deep (does it contain itself?)", 0) end
  local keys, r = {}, {}
  for k in pairs(v) do if type(k) == "string" or type(k) == "number" then keys[#keys + 1] = k end end
  sort(keys, function(a, b) if type(a) == type(b) then return a < b end return type(a) == "number" end)
  for _, k in ipairs(keys) do local x = dump(v[k], depth + 1); if x then r[#r + 1] = "[" .. dump(k, 0) .. "]=" .. x end end
  return "{" .. concat(r, ",") .. "}"
end
function H.save() local s = "return " .. dump({ store = store, opts = kept }, 0); if s ~= last then if C.save(s) then last = s end end end
function cw.save() H.save() end
do
  local text = C.saved()
  local f = text and load(text, "=saved", "t", {})
  local ok, t = pcall(f or function() end)
  if ok and type(t) == "table" then store = type(t.store) == "table" and t.store or {}; kept = type(t.opts) == "table" and t.opts or {}; last = text end
end
local real = setmetatable({}, { __index = function(_, k) if k == "store" then return store end return cw[k] end,
  __newindex = function(_, k, v) if k == "store" then error("fill cw.store instead of replacing it: cw.store.name = value", 2) end cw[k] = v end, __metatable = false })

function H.info(name, about, author, version) info.name, info.about, info.author, info.version = name, about, author, version end     -- from manifest.json
function H.stop() fire("stop") end

-- require "name": another file of the same mod folder
local loaded = {}
function require(name)
  need(name, "string", "the name"); if loaded[name] ~= nil then return loaded[name] end
  local text = C.file(name .. ".lua"); if not text then error('there is no "' .. name .. '.lua" next to main.lua', 2) end
  local f, e = load(text, "@" .. name .. ".lua", "t"); if not f then error(e, 0) end
  loaded[name] = true; local r = f(name); if r ~= nil then loaded[name] = r end
  return loaded[name]
end
_G.cw = real
return H
