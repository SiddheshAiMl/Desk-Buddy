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
    Button controls = new Button(this);
    controls.setText("Open dashboard");
    controls.setOnClickListener(v -> startActivity(new Intent(this, Dashboard.class)));
    layout.addView(controls);
    if (b == null && !prefs.getString("key", "").isEmpty())
      controls.performClick();
    label(
        "Use a trusted Wi-Fi network. Local HTTP sends the device key and metadata without encryption.",
        15);
    EditText ip = input("Device IPv4 address", prefs.getString("ip", ""));
    label(
        "The USB key is the dashboard password for user buddy. On your PC, send key in Serial Monitor at 115200 baud.",
        14);
    EditText key = input("USB key · 24 characters", prefs.getString("key", ""));
    key.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_PASSWORD);
    label("Name to show on the OLED when this dashboard opens", 15);
    EditText nickname = input("Phone name", prefs.getString("nickname", android.os.Build.MODEL));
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
          .putString("nickname", nickname.getText().toString().trim())
          .putString("city", coords.getText().toString().trim())
          .putString("alerts", app.getText().toString().trim())
          .apply();
      new Thread(() -> {
        boolean ok = hello(this);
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
  static String encodedName(Context ctx) {
    String name =
        ctx.getSharedPreferences("device", 0).getString("nickname", android.os.Build.MODEL);
    return android.net.Uri.encode(name.isEmpty() ? android.os.Build.MODEL : name);
  }
  static boolean hello(Context ctx) {
    return request(ctx, "/hello", "name=" + encodedName(ctx)) != null;
  }
  static boolean post(Context ctx, String data) {
    return request(ctx, "/set", data) != null;
  }
  static String request(Context ctx, String path, String data) {
    SharedPreferences prefs = ctx.getSharedPreferences("device", 0);
    String ip = prefs.getString("ip", "");
    if (ip.isEmpty())
      return null;
    HttpURLConnection c = null;
    try {
      c = (HttpURLConnection) new URL("http://" + ip + path).openConnection();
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
      if (data != null) {
        c.setDoOutput(true);
        try (java.io.OutputStream out = c.getOutputStream()) {
          out.write(data.getBytes(StandardCharsets.UTF_8));
        }
      }
      if (c.getResponseCode() != 200)
        return null;
      try (java.io.BufferedReader in = new java.io.BufferedReader(
               new java.io.InputStreamReader(c.getInputStream(), StandardCharsets.UTF_8))) {
        return in.readLine();
      }
    } catch (Exception e) {
      return null;
    } finally {
      if (c != null)
        c.disconnect();
    }
  }
}
