package local.deskbuddy;
import android.app.*;
import android.appwidget.*;
import android.content.*;
import android.os.SystemClock;
import android.widget.RemoteViews;
import org.json.JSONArray;

public class Widgets extends AppWidgetProvider {
  public static class Focus extends Widgets {}
  private static int previous = -1;
  static synchronized void onSnapshot(Context c, String raw) {
    try {
      JSONArray s = new JSONArray(raw);
      int state = s.getInt(29) * 1000 + s.getInt(19);
      if (previous == state)
        return;
      previous = state;
      ComponentName provider = new ComponentName(c, Focus.class);
      if (AppWidgetManager.getInstance(c).getAppWidgetIds(provider).length > 0)
        c.sendBroadcast(new Intent(c, Focus.class).setAction("local.deskbuddy.refresh"));
    } catch (org.json.JSONException ignored) {
    }
  }
  static PendingIntent action(Context c, Class<?> owner, String cmd, int code) {
    Intent i = new Intent(c, owner).setAction("local.deskbuddy." + cmd);
    return PendingIntent.getBroadcast(
        c, code, i, PendingIntent.FLAG_IMMUTABLE | PendingIntent.FLAG_UPDATE_CURRENT);
  }
  public void onReceive(Context c, Intent i) {
    String a = i.getAction();
    if (a == null || !a.startsWith("local.deskbuddy.")) {
      super.onReceive(c, i);
      return;
    }
    update(c, a.substring("local.deskbuddy.".length()));
  }
  public void onUpdate(Context c, AppWidgetManager m, int[] ids) {
    update(c, "refresh");
  }
  void update(Context c, String cmd) {
    PendingResult p = goAsync();
    new Thread(() -> {
      try {
        String data = cmd.equals("start") ? "20=1"
            : cmd.equals("pause")         ? "20=2"
            : cmd.equals("reset")         ? "20=3"
            : cmd.equals("wake")          ? "10=0&39=1&9=0"
            : cmd.equals("sleep")         ? "10=1"
            : cmd.equals("song")          ? "17=1"
                                          : null;
        if (data != null)
          Main.post(c, data);
        String raw = Main.request(c, "/state", null);
        JSONArray s = raw == null ? new JSONArray() : new JSONArray(raw);
        for (Class<?> owner : new Class<?>[] {Widgets.class, Focus.class}) {
          boolean timer = owner == Focus.class;
          RemoteViews r = new RemoteViews(c.getPackageName(), R.layout.controls);
          String[] labels = timer
              ? new String[] {s.optInt(29) == 2 ? "Resume" : "Start", "Pause", "Reset"}
              : new String[] {"Wake", "Sleep", "▶ / II"};
          String[] actions = timer ? new String[] {"start", "pause", "reset"}
                                   : new String[] {"wake", "sleep", "song"};
          int[] ids = {R.id.one, R.id.two, R.id.three};
          for (int n = 0; n < 3; n++) {
            r.setTextViewText(ids[n], labels[n]);
            r.setOnClickPendingIntent(ids[n], action(c, owner, actions[n], n));
          }
          r.setOnClickPendingIntent(R.id.title,
              PendingIntent.getActivity(
                  c, 0, new Intent(c, Main.class), PendingIntent.FLAG_IMMUTABLE));
          r.setOnClickPendingIntent(R.id.sync, action(c, owner, "refresh", 4));
          int phase = s.optInt(29);
          boolean run = timer && s.length() > 0 && (phase == 1 || phase == 3);
          if (timer
              && AppWidgetManager.getInstance(c).getAppWidgetIds(new ComponentName(c, owner)).length
                  > 0) {
            AlarmManager alarms = c.getSystemService(AlarmManager.class);
            PendingIntent refresh = action(c, owner, "refresh", 5);
            alarms.cancel(refresh);
            if (run)
              alarms.set(AlarmManager.ELAPSED_REALTIME,
                  SystemClock.elapsedRealtime() + 1000L * (1 + s.optInt(28)), refresh);
          }
          String name = timer ? (phase == 3  ? "Break"
                                : phase == 2 ? "Paused"
                                             : "Focus")
                              : "Desk Buddy";
          r.setTextViewText(R.id.title,
              s.length() == 0 ? "Open to connect"
                              : name
                      + (timer && !run ? "  "
                                  + (phase == 2 ? String.format(java.util.Locale.US, "%02d:%02d",
                                         s.optInt(28) / 60, s.optInt(28) % 60)
                                                : s.optInt(19) + " min")
                                       : ""));
          r.setViewVisibility(R.id.countdown, run ? 0 : 8);
          r.setChronometerCountDown(R.id.countdown, true);
          r.setBoolean(R.id.one, "setEnabled", !run);
          r.setBoolean(R.id.two, "setEnabled", !timer || run);
          r.setChronometer(
              R.id.countdown, SystemClock.elapsedRealtime() + 1000L * s.optInt(28), null, run);
          AppWidgetManager.getInstance(c).updateAppWidget(new ComponentName(c, owner), r);
        }
      } catch (Exception ignored) {
      } finally {
        p.finish();
      }
    }).start();
  }
}
