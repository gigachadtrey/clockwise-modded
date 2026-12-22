package mod.clockwise;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.PendingIntent;
import android.app.Service;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.content.pm.ServiceInfo;
import android.content.res.Configuration;
import android.os.Build;
import android.os.IBinder;

/** Keeps the pets alive while other apps are in front. */
public class PetService extends Service {
    private boolean running;
    private final BroadcastReceiver screen = new BroadcastReceiver() {
        @Override public void onReceive(Context c, Intent i) { Overlay.pause(Intent.ACTION_SCREEN_OFF.equals(i.getAction())); }
    };

    @Override public IBinder onBind(Intent intent) { return null; }

    @Override public int onStartCommand(Intent intent, int flags, int id) {
        if (intent != null && "stop".equals(intent.getAction())) { stopSelf(); return START_NOT_STICKY; }
        NotificationManager nm = getSystemService(NotificationManager.class);
        nm.createNotificationChannel(new NotificationChannel("pets", "Pets", NotificationManager.IMPORTANCE_LOW));
        PendingIntent stop = PendingIntent.getService(this, 0, new Intent(this, PetService.class).setAction("stop"), PendingIntent.FLAG_IMMUTABLE);
        Notification n = new Notification.Builder(this, "pets")
                .setSmallIcon(R.drawable.icon)
                .setContentTitle("Clockwise is out")
                .setContentText("Tap to send everyone home")
                .setContentIntent(stop)
                .build();
        if (Build.VERSION.SDK_INT >= 34) startForeground(1, n, ServiceInfo.FOREGROUND_SERVICE_TYPE_SPECIAL_USE);
        else startForeground(1, n);
        if (!running) {
            running = true;
            IntentFilter f = new IntentFilter(Intent.ACTION_SCREEN_OFF);
            f.addAction(Intent.ACTION_SCREEN_ON);
            registerReceiver(screen, f);
            Overlay.start(this, intent == null ? 0 : intent.getIntExtra("display", 0));
        }
        return START_NOT_STICKY;
    }

    @Override public void onConfigurationChanged(Configuration c) { if (running) Overlay.measure(); }

    @Override public void onDestroy() {
        if (running) { unregisterReceiver(screen); Overlay.stop(); }
        super.onDestroy();
        System.exit(0);      // the engine keeps its pets in globals: a fresh process is a fresh start
    }
}
