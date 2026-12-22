package mod.clockwise;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.Settings;
import android.view.Gravity;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;

/** The only screen: ask for the permission, start the pets, send them home. */
public class MainActivity extends Activity {
    private Button start;

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        LinearLayout box = new LinearLayout(this);
        box.setOrientation(LinearLayout.VERTICAL);
        box.setGravity(Gravity.CENTER_HORIZONTAL);
        int pad = (int) (24 * getResources().getDisplayMetrics().density);
        box.setPadding(pad, pad * 2, pad, pad);
        TextView text = new TextView(this);
        text.setText("Clockwise & family\n\nClockwise is by Cici. This is a mod of it.\n\n"
                + "Drag and throw a pet with your finger. Tap to poke. Double tap, press and hold "
                + "or right-click for the menu.\n\n"
                + "On Samsung DeX, open this app on the monitor and the pets appear there.\n");
        text.setTextSize(16);
        box.addView(text);
        start = new Button(this);
        start.setOnClickListener(v -> go());
        box.addView(start);
        Button settings = new Button(this);
        settings.setText("Friends and settings");
        settings.setOnClickListener(v -> { if (ready()) Overlay.settings(this); });
        box.addView(settings);
        Button each = new Button(this);
        each.setText("Pick a pet (actions, accessories)");
        each.setOnClickListener(v -> { if (ready()) Overlay.pets(this); });
        box.addView(each);
        TextView note = new TextView(this);
        note.setText("\nPets are a little see-through. To make them solid, turn on \"Clockwise solid pets\" in "
                + "Accessibility settings, then send everyone home and press Start. It does not read your screen. "
                + "If Android says the setting is restricted: App info, the three dots, Allow restricted settings.");
        box.addView(note);
        Button solid = new Button(this);
        solid.setText("Accessibility settings");
        solid.setOnClickListener(v -> startActivity(new Intent(Settings.ACTION_ACCESSIBILITY_SETTINGS)));
        box.addView(solid);
        Button numbers = new Button(this);
        numbers.setText("Show or hide speed numbers");
        numbers.setOnClickListener(v -> {
            boolean on = !getSharedPreferences("app", 0).getBoolean("speed", false);
            getSharedPreferences("app", 0).edit().putBoolean("speed", on).apply();
            Overlay.showSpeed = on;
        });
        box.addView(numbers);
        Button stop = new Button(this);
        stop.setText("Send everyone home");
        stop.setOnClickListener(v -> stopService(new Intent(this, PetService.class)));
        box.addView(stop);
        ScrollView scroll = new ScrollView(this);
        scroll.addView(box);
        setContentView(scroll);
        if (Build.VERSION.SDK_INT >= 33) requestPermissions(new String[] { "android.permission.POST_NOTIFICATIONS" }, 1);
    }

    @Override protected void onResume() {
        super.onResume();
        start.setText(Settings.canDrawOverlays(this) ? "Start" : "Allow \"Display over other apps\"");
    }

    private boolean ready() {
        if (Overlay.running()) return true;
        Toast.makeText(this, "Press Start first", Toast.LENGTH_SHORT).show();
        return false;
    }

    @Override protected void onPause() { super.onPause(); if (Overlay.running()) Overlay.left(); }

    private void go() {
        if (!Settings.canDrawOverlays(this)) {
            startActivity(new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION, Uri.parse("package:" + getPackageName())));
            return;
        }
        Intent i = new Intent(this, PetService.class);
        i.putExtra("display", getWindowManager().getDefaultDisplay().getDisplayId());
        startForegroundService(i);
    }
}
