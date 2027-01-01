package local.deskbuddy;
import android.service.notification.*;
import android.media.session.*;
import android.media.MediaMetadata;
import android.graphics.Bitmap;
import android.content.ComponentName;
import android.os.SystemClock;
import java.util.concurrent.*;
import java.net.*;
import org.json.JSONObject;

public class Bridge extends NotificationListenerService {
  ScheduledExecutorService worker;
  String last = "";
  long lastFull;
  static String artwork(MediaMetadata m) {
    Bitmap art = m.getBitmap(MediaMetadata.METADATA_KEY_ALBUM_ART);
    if (art == null)
      art = m.getBitmap(MediaMetadata.METADATA_KEY_ART);
    if (art == null || art.isRecycled())
      return "";
    Bitmap small = Bitmap.createScaledBitmap(art, 32, 32, true);
    StringBuilder hex = new StringBuilder("&cover=");
    int[] threshold = {32, 160, 224, 96};
    for (int y = 0; y < 32; y++)
      for (int x = 0; x < 32; x += 4) {
        int value = 0;
        for (int j = 0; j < 4; j++) {
          int c = small.getPixel(x + j, y);
          int gray = (77 * ((c >> 16) & 255) + 150 * ((c >> 8) & 255) + 29 * (c & 255)) >> 8;
          value = value * 2 + (gray > threshold[2 * (y % 2) + j % 2] ? 1 : 0);
        }
        hex.append(Integer.toHexString(value));
      }
    return hex.toString();
  }

  static String enc(String s) throws Exception {
    return URLEncoder.encode(s == null ? "" : s, "UTF-8");
  }
  public void onListenerConnected() {
    if (worker != null)
      worker.shutdownNow();
    worker = Executors.newSingleThreadScheduledExecutor();
    worker.scheduleWithFixedDelay(this::update, 0, 5, TimeUnit.SECONDS);
  }
  public void onListenerDisconnected() {
    if (worker != null)
      worker.shutdownNow();
  }
  public void onDestroy() {
    onListenerDisconnected();
    super.onDestroy();
  }
  static String reaction(String pkg, String category) {
    if (pkg.contains("calendar") || "event".equals(category) || "reminder".equals(category))
      return "calendar";
    if (pkg.contains("mail") || pkg.contains("outlook") || pkg.equals("com.google.android.gm")
        || "email".equals(category)) return "mail";
    if (pkg.contains("instagram") || pkg.contains("snapchat") || pkg.contains("facebook.katana")
        || pkg.contains("reddit") || "social".equals(category)) return "social";
    if (pkg.contains("steam") || pkg.contains("games") || pkg.contains("xbox")) return "game";
    if (pkg.contains("whatsapp") || pkg.contains("telegram") || pkg.contains("discord")
        || pkg.contains("messaging") || "msg".equals(category) || "call".equals(category))
      return "chat";
    return "ping";
  }
  long lastReaction;
  public void onNotificationPosted(StatusBarNotification sbn) {
    if (worker == null || worker.isShutdown()) return;
    String pkg = sbn.getPackageName();
    android.app.Notification n = sbn.getNotification();
    android.content.SharedPreferences prefs = getSharedPreferences("device", 0);
    boolean titles = pkg.equals(prefs.getString("alerts", ""));
    boolean react = prefs.getBoolean("reactions", true) && !sbn.isOngoing()
        && (n.flags & android.app.Notification.FLAG_GROUP_SUMMARY) == 0
        && !"transport".equals(n.category) && !"progress".equals(n.category)
        && !"service".equals(n.category) && !pkg.equals(getPackageName());
    long now = SystemClock.elapsedRealtime();
    if (react && lastReaction != 0 && now - lastReaction < 8000) react = false;
    if (react) lastReaction = now;
    String signal = react ? reaction(pkg, n.category) : "";
    CharSequence title = titles ? n.extras.getCharSequence("android.title") : null;
    if (signal.isEmpty() && title == null) return;
    worker.execute(() -> {
      try {
        String data = signal.isEmpty() ? "" : "notify=" + signal;
        if (title != null) data += (data.isEmpty() ? "" : "&") + "37=" + enc(title.toString());
        Main.post(this, data);
      } catch (Exception ignored) {}
    });
  }
  void update() {
    if (getSharedPreferences("device", 0).getString("ip", "").isEmpty())
      return;
    try {
      MediaSessionManager manager = getSystemService(MediaSessionManager.class);
      MediaController chosen = null;
      for (MediaController c : manager.getActiveSessions(new ComponentName(this, Bridge.class))) {
        if (c.getMetadata() == null || c.getPlaybackState() == null)
          continue;
        if (chosen == null)
          chosen = c;
        if (c.getPlaybackState().getState() == PlaybackState.STATE_PLAYING) {
          chosen = c;
          break;
        }
      }
      String data = "33=0&30=&31=&32=&34=&36=0";
      long position = 0;
      if (chosen != null) {
        PlaybackState s = chosen.getPlaybackState();
        MediaMetadata m = chosen.getMetadata();
        boolean playing = s.getState() == PlaybackState.STATE_PLAYING;
        position = Math.max(0, s.getPosition());
        if (playing && s.getLastPositionUpdateTime() > 0)
          position += (SystemClock.elapsedRealtime() - s.getLastPositionUpdateTime())
              * s.getPlaybackSpeed();
        data = "30=" + enc(m.getString(MediaMetadata.METADATA_KEY_TITLE))
            + "&31=" + enc(m.getString(MediaMetadata.METADATA_KEY_ARTIST))
            + "&32=" + enc(m.getString(MediaMetadata.METADATA_KEY_ALBUM))
            + "&33=" + (playing ? 1 : 2) + "&34=" + enc(chosen.getPackageName())
            + "&36=" + m.getLong(MediaMetadata.METADATA_KEY_DURATION) / 1000;
      }
      if (!data.equals(last) || chosen != null) {
        boolean full = !data.equals(last) || SystemClock.elapsedRealtime() - lastFull > 600000;
        String body =
            full ? data + (chosen == null ? "" : artwork(chosen.getMetadata())) + "&" : "";
        if (Main.post(this, body + "35=" + position / 1000)) {
          last = data;
          if (full)
            lastFull = SystemClock.elapsedRealtime();
        } else
          last = "";
      }
    } catch (Exception ignored) {
    }
  }
}
