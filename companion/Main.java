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
import android.graphics.drawable.GradientDrawable;

public class Main extends Activity {
  LinearLayout root;
  int dp(int n) {
    return Math.round(n * getResources().getDisplayMetrics().density);
  }
  void decorate(TextView view, int bg, int fg) {
    GradientDrawable shape = new GradientDrawable();
    shape.setColor(bg);
    shape.setCornerRadius(dp(18));
    view.setBackground(shape);
    view.setTextColor(fg);
    view.setPadding(dp(16), dp(13), dp(16), dp(13));
    LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(-1, -2);
    lp.bottomMargin = dp(10);
    root.addView(view, lp);
  }
  EditText input(String hint, String initial) {
    EditText e = new EditText(this);
    e.setHint(hint);
    e.setText(initial);
    e.setSingleLine(true);
    e.setHintTextColor(0xffa7bfd0);
    decorate(e, 0xff182c40, 0xffedf6ff);
    return e;
  }
  TextView label(String s, int size) {
    TextView v = new TextView(this);
    v.setText(s);
    v.setTextSize(size);
    v.setTextColor(0xffedf6ff);
    v.setPadding(0, dp(6), 0, dp(12));
    root.addView(v);
    return v;
  }
  Button button(String title, boolean primary) {
    Button b = new Button(this);
    b.setAllCaps(false);
    b.setText(title);
    decorate(b, primary ? 0xffedf6ff : 0xff223952, primary ? 0xff08192b : 0xffedf6ff);
    return b;
  }
  public void onCreate(Bundle state) {
    super.onCreate(state);
    getWindow().getDecorView().setSystemUiVisibility(0);
    SharedPreferences prefs = getSharedPreferences("device", 0);
    boolean saved = !prefs.getString("key", "").isEmpty();
    if (saved)
      Weather.schedule(this);
    if (state == null && saved && !getIntent().getBooleanExtra("settings", false)) {
      open();
      return;
    }
    ScrollView sc = new ScrollView(this);
    sc.setBackgroundColor(0xff09111d);
    root = new LinearLayout(this);
    root.setOrientation(1);
    root.setPadding(dp(22), dp(44), dp(22), dp(50));
    sc.addView(root);
    setContentView(sc);
    TextView heading = label("Desk Buddy", 26);
    heading.setTypeface(android.graphics.Typeface.DEFAULT_BOLD);
    android.graphics.drawable.Drawable robot = getDrawable(R.drawable.robot);
    robot.setBounds(0, 0, dp(58), dp(58));
    heading.setCompoundDrawables(robot, null, null, null);
    heading.setCompoundDrawablePadding(dp(14));
    heading.setGravity(android.view.Gravity.CENTER_VERTICAL);
    if (saved) {
      button("Back to dashboard", true).setOnClickListener(v -> open());
      label("Home screen", 19);
      button("Add focus timer", false).setOnClickListener(v -> pinWidget(Widgets.Focus.class));
      button("Add wake, sleep & music", false).setOnClickListener(v -> pinWidget(Widgets.class));
    }
    label(saved ? "Your connection" : "Let’s pair up", 22);
    label(
        "Use the same trusted Wi-Fi. Tap the sensor five times quickly and enter the six digits shown on the OLED. Without a touch sensor or display, send \"pair\" over USB and read the code there. It lasts one minute.",
        15);
    EditText code = input(saved ? "Leave blank to keep pairing" : "Pairing code", "");
    code.setInputType(InputType.TYPE_CLASS_NUMBER | InputType.TYPE_NUMBER_VARIATION_PASSWORD);
    TextView result = label("", 14);
    Button pair = button(saved ? "Save & reconnect" : "Pair my buddy", true);
    label("Device address", 15);
    EditText host = input("deskbuddy.local", prefs.getString("ip", "deskbuddy.local"));
    label("If discovery fails, use the IP on the OLED Status page or in the USB log. Local HTTP is unencrypted.", 14);
    label("Name shown on the OLED", 15);
    EditText name = input("Phone name", prefs.getString("nickname", android.os.Build.MODEL));
    label("Notification reactions", 18);
    CheckBox reactions = new CheckBox(this);
    reactions.setText("Send reaction categories to Buddy");
    reactions.setTextColor(0xffedf6ff);
    reactions.setChecked(prefs.getBoolean("reactions", true));
    reactions.setOnCheckedChangeListener((button, checked) ->
        prefs.edit().putBoolean("reactions", checked).apply());
    root.addView(reactions);
    label("With notification access, Buddy reacts to chat, mail, social, calendar, game and other alerts. Only the selected app below can share titles.", 14);
    label("Optional notification titles", 18);
    EditText app = input("Android package name", prefs.getString("alerts", ""));
    label(
        "Leave blank for none. Notification access lets the companion read notifications and media sessions. Track details sync to Blynk. Weather works independently.",
        14);
    button("Notification access", false)
        .setOnClickListener(
            v -> startActivity(new Intent(Settings.ACTION_NOTIFICATION_LISTENER_SETTINGS)));
    pair.setOnClickListener(v -> {
      String address = host.getText().toString().trim(), pin = code.getText().toString().trim();
      String nickname = name.getText().toString().trim(), alerts = app.getText().toString().trim();
      if (address.isEmpty())
        address = "deskbuddy.local";
      final String target = address;
      boolean reuse = saved && pin.isEmpty() && target.equals(prefs.getString("ip", ""));
      if (!reuse && !pin.matches("[0-9]{6}")) {
        result.setText("Enter a fresh six-digit code.");
        return;
      }
      pair.setEnabled(false);
      result.setText("Looking for Desk Buddy…");
      new Thread(() -> {
        String key = reuse ? prefs.getString("key", "")
                           : connect(target, "", "/pair", "code=" + pin + "&app=1");
        boolean ok = key != null && key.matches("[a-f0-9]{24}")
            && connect(target, key, "/state", null) != null;
        if (ok) {
          prefs.edit()
              .putString("ip", target)
              .putString("key", key)
              .putString("nickname", nickname)
              .putString("alerts", alerts)
              .apply();
          Weather.schedule(this);
        }
        runOnUiThread(() -> {
          pair.setEnabled(true);
          if (ok)
            open();
          else
            result.setText("Check the address and Wi-Fi. Get a new code from the sensor or USB.");
        });
      }).start();
    });
  }
  void open() {
    startActivity(new Intent(this, Dashboard.class).addFlags(Intent.FLAG_ACTIVITY_CLEAR_TOP));
    finish();
  }
  void pinWidget(Class<?> provider) {
    android.appwidget.AppWidgetManager manager =
        android.appwidget.AppWidgetManager.getInstance(this);
    if (!manager.isRequestPinAppWidgetSupported()
        || !manager.requestPinAppWidget(new ComponentName(this, provider), null, null))
      Toast
          .makeText(this, "Long press your home screen and choose Widgets → Desk Buddy",
              Toast.LENGTH_LONG)
          .show();
  }
  static boolean post(Context c, String data) {
    return request(c, "/set", data) != null;
  }
  static String request(Context ctx, String path, String data) {
    SharedPreferences prefs = ctx.getSharedPreferences("device", 0);
    return connect(prefs.getString("ip", ""), prefs.getString("key", ""), path, data);
  }
  static String connect(String host, String key, String path, String data) {
    HttpURLConnection c = null;
    try {
      if (!host.equals("deskbuddy.local") && !host.matches("[0-9]{1,3}(\\.[0-9]{1,3}){3}"))
        return null;
      InetAddress ip = InetAddress.getByName(host);
      if (!ip.isSiteLocalAddress() || !(ip instanceof Inet4Address))
        return null;
      c = (HttpURLConnection) new URL("http://" + ip.getHostAddress() + path)
              .openConnection(Proxy.NO_PROXY);
      c.setInstanceFollowRedirects(false);
      c.setUseCaches(false);
      c.setConnectTimeout(2500);
      boolean ota = path.equals("/update");
      c.setReadTimeout(ota ? 150000 : 4000);
      c.setRequestProperty("X-Buddy", "1");
      c.setRequestProperty("Content-Type",
          path.equals("/frames") ? "text/plain" : "application/x-www-form-urlencoded");
      if (!key.isEmpty())
        c.setRequestProperty("Authorization",
            "Basic "
                + Base64.encodeToString(
                    ("buddy:" + key).getBytes(StandardCharsets.UTF_8), Base64.NO_WRAP));
      if (ota) {
        if (data == null || data.length() > 2621600) return null;
        byte[] image = Base64.decode(data, Base64.NO_WRAP);
        if (image.length < 1140 || image.length > 1966196) return null;
        String boundary = "Buddy" + java.util.UUID.randomUUID();
        byte[] prefix = ("--" + boundary + "\r\nContent-Disposition: form-data; name=\"firmware\";"
            + " filename=\"DeskBuddy.dbota\"\r\nContent-Type: application/octet-stream\r\n\r\n")
            .getBytes(StandardCharsets.US_ASCII);
        byte[] suffix = ("\r\n--" + boundary + "--\r\n").getBytes(StandardCharsets.US_ASCII);
        c.setRequestProperty("Content-Type", "multipart/form-data; boundary=" + boundary);
        c.setDoOutput(true);
        c.setFixedLengthStreamingMode(prefix.length + image.length + suffix.length);
        try (java.io.OutputStream out = c.getOutputStream()) {
          out.write(prefix);
          out.write(image);
          out.write(suffix);
        }
      } else if (data != null) {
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
