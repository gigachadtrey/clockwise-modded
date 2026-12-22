package mod.clockwise;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.Context;
import android.content.Intent;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.PixelFormat;
import android.graphics.Rect;
import android.graphics.RectF;
import android.hardware.display.DisplayManager;
import android.media.AudioAttributes;
import android.media.SoundPool;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import android.text.Layout;
import android.text.StaticLayout;
import android.text.TextPaint;
import android.util.DisplayMetrics;
import android.util.Log;
import android.util.SparseArray;
import android.util.SparseIntArray;
import android.view.Choreographer;
import android.view.ContextThemeWrapper;
import android.view.Display;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewConfiguration;
import android.view.WindowInsets;
import android.view.WindowManager;
import android.view.WindowMetrics;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.List;
import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;

/** Everything the engine (main_android.c) needs from Android: windows, drawing, touch, sound, menu, settings. */
final class Overlay {
    static { System.loadLibrary("clockwise"); }

    private static native void boot(int w, int h, float scale, int slop, double now);
    private static native void frame(double now);
    private static native void resize(int w, int h);
    private static native boolean down(int who, int x, int y, boolean dbl);
    private static native void pointer(int x, int y, boolean down);
    private static native void menu(int who);
    private static native void command(int who, int cmd);
    private static native String name(int who);

    private static PetService service;
    private static Context ctx;
    private static WindowManager wm;
    private static float density;
    private static float res = 1;       // screen pixels per engine pixel: the engine draws small and the GPU scales it up
    private static int offX, offY, vw, vh, slop;
    private static boolean paused, stopped;
    private static Activity host;       // set while the app's own screen is asking for a menu
    private static final Handler ui = new Handler(Looper.getMainLooper());
    private static final SparseArray<Item> pets = new SparseArray<>(), bubbles = new SparseArray<>();
    private static final SparseArray<Touch> touches = new SparseArray<>();
    private static Layer layer;
    private static WindowManager layerWm;
    private static boolean dirty;
    static boolean showSpeed;
    private static String speed = "measuring...";
    private static long drawNs, movedNs, lastMove;
    private static int moves;
    private static SoundPool pool;
    private static final SparseIntArray sounds = new SparseIntArray();

    static void start(PetService s, int displayId) {
        service = s;
        DisplayManager dm = s.getSystemService(DisplayManager.class);
        Display d = dm.getDisplay(displayId);
        if (d == null) d = dm.getDisplay(Display.DEFAULT_DISPLAY);
        Context dc = s.createDisplayContext(d);
        ctx = Build.VERSION.SDK_INT >= 30 ? dc.createWindowContext(WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY, null) : dc;
        wm = (WindowManager) ctx.getSystemService(Context.WINDOW_SERVICE);
        density = ctx.getResources().getDisplayMetrics().density;
        slop = ViewConfiguration.get(ctx).getScaledTouchSlop();
        res = Math.max(1f, Math.min(2f, density));
        pool = new SoundPool.Builder().setMaxStreams(6)
                .setAudioAttributes(new AudioAttributes.Builder().setUsage(AudioAttributes.USAGE_GAME).build()).build();
        size();
        addLayer(s, d);
        showSpeed = s.getSharedPreferences("app", 0).getBoolean("speed", false);
        boot((int) (vw / res), (int) (vh / res), density * 0.8f / res, (int) (slop / res), System.nanoTime() / 1e9);
        Log.i("Clockwise", "started " + vw + "x" + vh + " pets=" + pets.size());
        Choreographer.getInstance().postFrameCallback(tick);
    }

    private static final Choreographer.FrameCallback tick = new Choreographer.FrameCallback() {
        int n, k;
        long since, work, worst;
        @Override public void doFrame(long t) {
            if (stopped || paused) return;
            long a = System.nanoTime();
            frame(a / 1e9);
            follow();
            if (dirty) { dirty = false; layer.invalidate(); }
            long b = System.nanoTime(), took = b - a;
            work += took; worst = Math.max(worst, took); n++; k++;
            if (since == 0) since = a;
            if (b - since > 1_000_000_000L) {
                speed = "pets " + pets.size() + "  fps " + Math.round(k * 1e9 / (b - since)) + "  engine " + work / k / 100_000 / 10.0
                        + "ms (worst " + worst / 1_000_000 + ")  draw " + drawNs / k / 100_000 / 10.0 + "ms  touch " + movedNs / k / 100_000 / 10.0 + "ms";
                Touch first = touches.size() > 0 ? touches.valueAt(0) : null;
                Log.i("Clockwise", "alive frames=" + n + " " + speed + " moves=" + moves
                        + (first != null && first.shown ? " at=" + (first.lp.x + first.lp.width / 2) + "," + (first.lp.y + first.lp.height / 2) : ""));
                since = b; work = 0; worst = 0; k = 0; drawNs = 0; movedNs = 0; moves = 0;
                changed();
            }
            Choreographer.getInstance().postFrameCallback(this);
        }
    };

    static void pause(boolean p) {
        if (p == paused) return;
        paused = p;
        if (!p) Choreographer.getInstance().postFrameCallback(tick);
    }

    static void stop() {
        stopped = true;
        for (int i = 0; i < touches.size(); i++) touches.valueAt(i).remove();
        if (layer != null) { layerWm.removeViewImmediate(layer); layer = null; }
    }

    /* With the optional accessibility service the layer is a trusted one and can be solid. Without it, Android 12+ blocks
       every touch underneath a see-through overlay that is more than 80% opaque. */
    private static void addLayer(PetService s, Display d) {
        SmoothService solid = SmoothService.instance;
        Context c = ctx;
        int type = WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY;
        if (solid != null) {
            type = WindowManager.LayoutParams.TYPE_ACCESSIBILITY_OVERLAY;
            Context dc = solid.createDisplayContext(d);
            c = Build.VERSION.SDK_INT >= 31 ? dc.createWindowContext(type, null) : dc;
        }
        layerWm = (WindowManager) c.getSystemService(Context.WINDOW_SERVICE);
        layer = new Layer(c);
        WindowManager.LayoutParams lp = params(WindowManager.LayoutParams.MATCH_PARENT, WindowManager.LayoutParams.MATCH_PARENT, false);
        lp.type = type;
        if (solid == null) lp.alpha = 0.8f;
        layerWm.addView(layer, lp);
        Log.i("Clockwise", solid != null ? "layer=accessibility (solid)" : "layer=overlay (80%)");
    }

    /* ---------- the screen: the part between the status bar and the navigation bar ---------- */
    private static void size() {
        if (Build.VERSION.SDK_INT >= 30) {
            WindowMetrics m = wm.getMaximumWindowMetrics();
            android.graphics.Insets in = m.getWindowInsets().getInsetsIgnoringVisibility(WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout());
            offX = in.left; offY = in.top;
            vw = m.getBounds().width() - in.left - in.right;
            vh = m.getBounds().height() - in.top - in.bottom;
        } else {
            DisplayMetrics m = new DisplayMetrics();
            wm.getDefaultDisplay().getMetrics(m);
            offX = 0; offY = 0; vw = m.widthPixels; vh = m.heightPixels;
        }
    }

    static void measure() { ui.postDelayed(() -> { if (!stopped) { size(); resize((int) (vw / res), (int) (vh / res)); } }, 200); }

    private static WindowManager.LayoutParams params(int w, int h, boolean touch) {
        int flags = WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE | WindowManager.LayoutParams.FLAG_NOT_TOUCH_MODAL
                | WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN | WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS;
        if (!touch) flags |= WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
        WindowManager.LayoutParams p = new WindowManager.LayoutParams(w, h, WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY, flags, PixelFormat.TRANSLUCENT);
        p.gravity = Gravity.TOP | Gravity.LEFT;
        if (Build.VERSION.SDK_INT >= 30) { p.setFitInsetsTypes(0); p.layoutInDisplayCutoutMode = 3; }
        return p;
    }

    /* ---------- drawing: everything goes on ONE see-through layer (dozens of moving windows are far too slow) ---------- */
    private static final class Item {
        Bitmap bmp;
        int x, y, alpha;          // engine pixels
        boolean shown;
    }

    private static final class Layer extends View {
        final SparseArray<int[]> ropes = new SparseArray<>();
        Bitmap blood;
        private final Paint p = new Paint(Paint.ANTI_ALIAS_FLAG), pic = new Paint(Paint.FILTER_BITMAP_FLAG);
        Layer(Context c) { super(c); }

        @Override protected void onDraw(Canvas c) {
            long began = System.nanoTime();
            c.translate(offX, offY);
            c.save();
            c.scale(res, res);
            if (blood != null) c.drawBitmap(blood, 0, 0, null);
            float w = 2.5f * density / res;
            for (int i = 0; i < ropes.size(); i++) {
                int id = ropes.keyAt(i);
                int[] q = ropes.valueAt(i);
                p.setStyle(Paint.Style.STROKE);
                p.setStrokeCap(Paint.Cap.ROUND);
                if (id >= 1002) {
                    p.setStyle(Paint.Style.FILL); p.setColor(0xff968470);
                    for (int k = 0; k + 1 < q.length; k += 2) c.drawRect(q[k] - w / 2, q[k + 1] - w / 2, q[k] + w / 2, q[k + 1] + w / 2, p);
                } else if (id >= 1000) {
                    p.setColor(0xffff1414); p.setStrokeWidth(w * 2); c.drawLine(q[0], q[1], q[2], q[3], p);
                    p.setColor(0xffffe0d6); p.setStrokeWidth(w * 0.7f); c.drawLine(q[0], q[1], q[2], q[3], p);
                } else {
                    p.setColor(0xffc79a52); p.setStrokeWidth(w);
                    for (int k = 0; k + 3 < q.length; k += 2) c.drawLine(q[k], q[k + 1], q[k + 2], q[k + 3], p);
                }
            }
            for (int i = 0; i < pets.size(); i++) {
                Item s = pets.valueAt(i);
                if (!s.shown) continue;
                pic.setAlpha(s.alpha);
                c.drawBitmap(s.bmp, s.x, s.y, pic);
            }
            c.restore();
            for (int i = 0; i < bubbles.size(); i++) {      // bubbles are drawn at full resolution so the text stays sharp
                Item s = bubbles.valueAt(i);
                if (!s.shown) continue;
                pic.setAlpha(s.alpha);
                // glued to the top of its pet, so the two can never drift apart or move at different times
                Item pet = pets.get(bubbles.keyAt(i));
                float bx = s.x * res, by = s.y * res;
                if (pet != null && pet.shown) {
                    bx = (pet.x + pet.bmp.getWidth() / 2f) * res - s.bmp.getWidth() / 2f;
                    by = pet.y * res - s.bmp.getHeight();
                    bx = Math.max(0, Math.min(bx, vw - s.bmp.getWidth()));
                    by = Math.max(0, by);
                }
                c.drawBitmap(s.bmp, bx, by, pic);
            }
            drawNs += System.nanoTime() - began;
            if (showSpeed) {
                p.setStyle(Paint.Style.FILL); p.setTextSize(14 * density);
                p.setColor(0xff000000); c.drawRect(0, 0, p.measureText(speed) + 16 * density, 20 * density, p);
                p.setColor(0xffffffff); c.drawText(speed, 8 * density, 15 * density, p);
            }
        }
    }

    /* ---------- touch: an empty window over each pet. It draws nothing and is moved only now and then ---------- */
    private static final class Touch extends View {
        final int who;
        WindowManager.LayoutParams lp;
        boolean shown, held;
        private float downX, downY;
        private long lastTap;
        private final Runnable hold;

        Touch(int who) {
            super(ctx);
            this.who = who;
            hold = () -> menu(who);
        }

        private int wantX, wantY, wantW, wantH;

        /** How far the window is from where its pet is now; a missing window is added at once. */
        int want(Item s) {
            wantW = (int) (s.bmp.getWidth() * res); wantH = (int) (s.bmp.getHeight() * res);
            wantX = (int) (s.x * res) + offX; wantY = (int) (s.y * res) + offY;
            if (!shown) {
                lp = params(wantW, wantH, true);
                lp.x = wantX; lp.y = wantY;
                lp.alpha = 0f;          // nothing to see, so Android need not composite it
                wm.addView(this, lp);
                shown = true;
                return 0;
            }
            if (held) return 0;
            return Math.abs(lp.x - wantX) + Math.abs(lp.y - wantY) + Math.abs(lp.width - wantW) / 2 + Math.abs(lp.height - wantH) / 2;
        }

        void move() {
            lp.x = wantX; lp.y = wantY; lp.width = wantW; lp.height = wantH;
            wm.updateViewLayout(this, lp);
        }

        void remove() { removeCallbacks(hold); if (shown) { wm.removeViewImmediate(this); shown = false; } }

        @Override public boolean onTouchEvent(MotionEvent e) {
            int x = (int) ((e.getRawX() - offX) / res), y = (int) ((e.getRawY() - offY) / res);
            switch (e.getActionMasked()) {
                case MotionEvent.ACTION_DOWN:
                    host = null;
                    Log.i("Clockwise", "touched " + who);
                    if ((e.getButtonState() & MotionEvent.BUTTON_SECONDARY) != 0) { menu(who); return true; }
                    boolean dbl = e.getEventTime() - lastTap < 350;
                    lastTap = dbl ? 0 : e.getEventTime();
                    downX = e.getRawX(); downY = e.getRawY();
                    held = true;
                    if (down(who, x, y, dbl)) { removeCallbacks(hold); break; }
                    postDelayed(hold, ViewConfiguration.getLongPressTimeout());
                    break;
                case MotionEvent.ACTION_MOVE:
                    if (Math.abs(e.getRawX() - downX) + Math.abs(e.getRawY() - downY) > slop) { removeCallbacks(hold); pointer(x, y, true); }
                    break;
                case MotionEvent.ACTION_UP:
                case MotionEvent.ACTION_CANCEL:
                    held = false;
                    removeCallbacks(hold);
                    pointer(x, y, false);
                    break;
                default:
            }
            return true;
        }
    }

    private static Bitmap bitmap(int[] px, int w, int h, Bitmap old) {
        Bitmap b = old != null && old.getWidth() == w && old.getHeight() == h ? old : Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
        b.copyPixelsFromBuffer(java.nio.IntBuffer.wrap(px));
        return b;
    }

    private static void changed() { dirty = true; }

    /* ---------- called by the engine ---------- */
    static void present(int id, int[] px, int w, int h, int x, int y, int alpha) {
        Item s = pets.get(id);
        if (s == null) pets.put(id, s = new Item());
        s.bmp = bitmap(px, w, h, s.bmp);
        s.x = x; s.y = y; s.alpha = alpha; s.shown = true;
        changed();
    }

    static void move(int id, int x, int y, int alpha) {
        Item s = pets.get(id);
        if (s != null) { s.x = x; s.y = y; s.alpha = alpha; changed(); }
    }

    /* Moving a window is slow (a round trip to the system), so all the touch windows share ten moves a second. */
    private static void follow() {
        Touch worstOne = null;
        int worstBy = 24;
        for (int i = 0; i < pets.size(); i++) {
            int id = pets.keyAt(i);
            Touch t = touches.get(id);
            if (t == null) touches.put(id, t = new Touch(id));
            int by = t.want(pets.valueAt(i));
            if (by > worstBy) { worstBy = by; worstOne = t; }
        }
        long now = System.nanoTime();
        if (worstOne != null && now - lastMove > 100_000_000L) {
            worstOne.move();
            lastMove = now; moves++;
            movedNs += System.nanoTime() - now;
        }
    }

    static void petGone(int id) {
        Touch t = touches.get(id);
        if (t != null) { if (t.held) pointer(-100000, -100000, false); t.remove(); touches.remove(id); }
        pets.remove(id);
        bubbles.remove(id);
        changed();
    }

    static int bubble(int id, String text) {
        TextPaint tp = new TextPaint(Paint.ANTI_ALIAS_FLAG);
        tp.setTextSize(13 * density);
        tp.setColor(0xff221e2a);
        int pad = (int) (8 * density), tail = (int) (8 * density), max = (int) (200 * density);
        int tw = (int) Math.min(max, Math.ceil(Layout.getDesiredWidth(text, tp)));
        StaticLayout l = StaticLayout.Builder.obtain(text, 0, text.length(), tp, Math.max(1, tw)).build();
        int w = tw + pad * 2 + 4, h = l.getHeight() + pad * 2 + tail + 4;
        Bitmap b = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
        Canvas c = new Canvas(b);
        Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);
        android.graphics.Path path = new android.graphics.Path();
        path.addRoundRect(new RectF(2, 2, w - 2, h - tail - 2), pad, pad, android.graphics.Path.Direction.CW);
        p.setColor(0xf7ffffff);
        c.drawPath(path, p);
        p.setStyle(Paint.Style.STROKE); p.setStrokeWidth(1.5f * density); p.setColor(0xff2a2230);
        c.drawPath(path, p);
        p.setStyle(Paint.Style.FILL);
        android.graphics.Path t = new android.graphics.Path();
        t.moveTo(w / 2f - tail / 2f, h - tail - 3); t.lineTo(w / 2f, h - 2); t.lineTo(w / 2f + tail / 2f, h - tail - 3); t.close();
        c.drawPath(t, p);
        c.translate(pad + 2, pad + 2);
        l.draw(c);
        Item s = bubbles.get(id);
        if (s == null) bubbles.put(id, s = new Item());
        s.bmp = b;
        s.shown = false;
        return ((int) (w / res) & 0xffff) | (((int) (h / res) & 0xffff) << 16);
    }

    static void bubbleAt(int id, int x, int y, int alpha) {
        Item s = bubbles.get(id);
        if (s != null) { s.x = x; s.y = y; s.alpha = alpha; s.shown = true; changed(); }
    }

    static void bubbleHide(int id) { Item s = bubbles.get(id); if (s != null) { s.shown = false; changed(); } }

    static void rope(int id, int[] xy) {
        if (xy == null) { if (layer.ropes.get(id) == null) return; layer.ropes.remove(id); }
        else layer.ropes.put(id, xy);
        changed();
    }

    static void blood(int[] px, int x, int y, int w, int h) {
        int bw = (int) (vw / res), bh = (int) (vh / res);
        if (layer.blood == null || layer.blood.getWidth() != bw || layer.blood.getHeight() != bh) layer.blood = Bitmap.createBitmap(bw, bh, Bitmap.Config.ARGB_8888);
        Bitmap part = bitmap(px, w, h, null);
        Paint p = new Paint();
        p.setXfermode(new android.graphics.PorterDuffXfermode(android.graphics.PorterDuff.Mode.SRC));
        new Canvas(layer.blood).drawBitmap(part, null, new Rect(x, y, x + w, y + h), p);
        changed();
    }

    static void bloodClear() { if (layer != null && layer.blood != null) { layer.blood = null; changed(); } }

    /* ---------- settings and sounds ---------- */
    static void store(byte[] b) {
        try (FileOutputStream o = new FileOutputStream(new File(service.getFilesDir(), "settings.txt"))) { o.write(b); }
        catch (IOException e) { Log.w("Clockwise", e); }
    }

    static byte[] load() {
        try { return Files.readAllBytes(new File(service.getFilesDir(), "settings.txt").toPath()); }
        catch (IOException e) { return null; }
    }

    static void soundLoad(int kind, byte[] wav) {
        File f = new File(service.getCacheDir(), "s" + kind + ".wav");
        try (FileOutputStream o = new FileOutputStream(f)) { o.write(wav); }
        catch (IOException e) { Log.w("Clockwise", e); return; }
        sounds.put(kind, pool.load(f.getPath(), 1));
    }

    static void soundPlay(int kind) {
        int id = sounds.get(kind, -1);
        if (id < 0) return;
        if (pool.play(id, 1, 1, 1, 0, 1) == 0) ui.postDelayed(() -> pool.play(id, 1, 1, 1, 0, 1), 300);   // still loading
    }

    static void quit() { ui.post(() -> service.stopSelf()); }

    /* ---------- the app's own screen ---------- */
    static boolean running() { return ctx != null && !stopped; }

    static void settings(Activity a) { host = a; menu(-1); }

    static void pets(Activity a) {
        List<Integer> ids = new ArrayList<>();
        List<CharSequence> names = new ArrayList<>();
        for (int i = 0; i < 64; i++) { String n = name(i); if (n != null) { ids.add(i); names.add(n); } }
        new AlertDialog.Builder(a).setTitle("Who?")
                .setItems(names.toArray(new CharSequence[0]), (d, i) -> { host = a; menu(ids.get(i)); })
                .show();
    }

    static void left() { host = null; }

    /* ---------- the menu: over other apps from a pet, or inside the app ---------- */
    static void menu(byte[] json, int who) {
        try { show(new JSONArray(new String(json, StandardCharsets.UTF_8)), who); }
        catch (JSONException e) { Log.w("Clockwise", e); }
    }

    private static void show(JSONArray items, int who) throws JSONException {
        List<JSONObject> rows = new ArrayList<>();
        List<CharSequence> names = new ArrayList<>();
        String title = null;
        for (int i = 0; i < items.length(); i++) {
            JSONObject o = items.getJSONObject(i);
            int kind = o.getInt("y");
            if (kind == 2) continue;
            if (kind == 1 && i == 0) { title = o.getString("t"); continue; }
            rows.add(o);
            names.add((o.getInt("k") != 0 ? "\u2713 " : "") + o.getString("t") + (kind == 3 ? "  \u25b8" : ""));
        }
        AlertDialog.Builder b = new AlertDialog.Builder(host != null ? host : new ContextThemeWrapper(ctx, android.R.style.Theme_DeviceDefault_Dialog_Alert));
        if (title != null) b.setTitle(title);
        b.setItems(names.toArray(new CharSequence[0]), (d, i) -> {
            JSONObject o = rows.get(i);
            try {
                if (o.getInt("y") == 3) show(o.optJSONArray("s") == null ? new JSONArray() : o.getJSONArray("s"), who);
                else if (o.getInt("y") == 0) command(who, o.getInt("c"));
            } catch (JSONException e) { Log.w("Clockwise", e); }
        });
        AlertDialog d = b.create();
        if (host == null) d.getWindow().setType(WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY);
        d.show();
    }
}
