package local.deskbuddy;
import android.app.Activity;
import android.os.Bundle;
import android.content.*;
import android.widget.*;
import android.provider.Settings;
import android.text.InputType;
import java.net.*;
import java.nio.charset.StandardCharsets;
import android.util.Base64;

public class Main extends Activity {
  LinearLayout layout;
  EditText input(String hint, String initial) {
    EditText e = new EditText(this);
    e.setHint(hint);
    e.setSingleLine(true);
    e.setText(initial);
    layout.addView(e);
    return e;
  }
  TextView label(String text, int size) {
    TextView t = new TextView(this);
    t.setText(text);
    t.setTextSize(size);
    t.setPadding(0, 24, 0, 16);
    layout.addView(t);
    return t;
  }
  public void onCreate(Bundle b) {
    super.onCreate(b);
    ScrollView sc = new ScrollView(this);
    layout = new LinearLayout(this);
    layout.setOrientation(1);
    layout.setPadding(48, 96, 48, 80);
    sc.addView(layout);
    setContentView(sc);
    SharedPreferences prefs = getSharedPreferences("device", 0);
    label("Desk Buddy", 30);
    label(
        "Use a trusted Wi-Fi network. Local HTTP sends the device key and metadata without encryption.",
        15);
    EditText ip = input("Device IPv4 address", prefs.getString("ip", ""));
    EditText key = input("USB key", prefs.getString("key", ""));
    key.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_PASSWORD);
    label(
        "Optional weather · Open-Meteo receives these coordinates every 30 minutes while connected.",
        14);
    EditText coords = input("City latitude,longitude", prefs.getString("city", ""));
    label(
        "Optional alerts · enter one Android package name to show its notification titles. Leave blank for none.",
        14);
    EditText app = input("Package name", prefs.getString("alerts", ""));
    Button save = new Button(this);
    save.setText("Save and test");
    layout.addView(save);
    TextView result = label("", 15);
    save.setOnClickListener(view -> {
      String host = ip.getText().toString().trim(), secret = key.getText().toString().trim();
      if (!host.matches("[0-9]{1,3}(\\.[0-9]{1,3}){3}") || !secret.matches("[a-f0-9]{24}")) {
        result.setText("Check address and key");
        return;
      }
      try {
        if (!InetAddress.getByName(host).isSiteLocalAddress()) {
          result.setText("Use a private LAN address");
          return;
        }
      } catch (Exception ex) {
        return;
      }
      prefs.edit()
          .putString("ip", host)
          .putString("key", secret)
          .putString("city", coords.getText().toString().trim())
          .putString("alerts", app.getText().toString().trim())
          .apply();
      new Thread(() -> {
        boolean ok = post(this, "37=Phone+connected");
        runOnUiThread(() -> result.setText(ok ? "Connected" : "Check Wi-Fi, IP and key"));
      }).start();
    });
    label(
        "Notification access allows Android to share active media sessions. Track metadata goes to your device and its linked Blynk account. Revoke access to stop.",
        15);
    Button open = new Button(this);
    open.setText("Notification access");
    layout.addView(open);
    open.setOnClickListener(
        v -> startActivity(new Intent(Settings.ACTION_NOTIFICATION_LISTENER_SETTINGS)));
  }
  static boolean post(Context ctx, String data) {
    SharedPreferences prefs = ctx.getSharedPreferences("device", 0);
    String ip = prefs.getString("ip", "");
    if (ip.isEmpty())
      return false;
    HttpURLConnection c = null;
    try {
      c = (HttpURLConnection) new URL("http://" + ip + "/set").openConnection();
      c.setInstanceFollowRedirects(false);
      c.setConnectTimeout(2000);
      c.setReadTimeout(2500);
      c.setRequestProperty("X-Buddy", "1");
      c.setRequestProperty("Content-Type", "application/x-www-form-urlencoded");
      c.setRequestProperty("Authorization",
          "Basic "
              + Base64.encodeToString(
                  ("buddy:" + prefs.getString("key", "")).getBytes(StandardCharsets.UTF_8),
                  Base64.NO_WRAP));
      c.setDoOutput(true);
      try (java.io.OutputStream out = c.getOutputStream()) {
        out.write(data.getBytes(StandardCharsets.UTF_8));
      }
      return c.getResponseCode() == 200;
    } catch (Exception e) {
      return false;
    } finally {
      if (c != null)
        c.disconnect();
    }
  }
}
