package mod.clockwise;

import android.accessibilityservice.AccessibilityService;
import android.content.Intent;
import android.view.accessibility.AccessibilityEvent;

/** Optional "solid pets". It reads nothing and reacts to nothing: being an accessibility service is only what lets the
 *  pets' drawing layer be fully opaque without blocking touches underneath. */
public class SmoothService extends AccessibilityService {
    static SmoothService instance;

    @Override protected void onServiceConnected() { instance = this; }
    @Override public void onAccessibilityEvent(AccessibilityEvent e) { }
    @Override public void onInterrupt() { }
    @Override public boolean onUnbind(Intent i) { instance = null; return super.onUnbind(i); }
}
