package local.deskbuddy;
import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.webkit.*;
import android.widget.*;
import android.hardware.*;
import org.json.JSONObject;
import java.util.concurrent.*;

public class Dashboard extends Activity implements SensorEventListener {
  final ExecutorService io = Executors.newSingleThreadExecutor();
  WebView web;
  ValueCallback<Uri[]> files;
  String export;
  SensorManager sensors;
  long lastPulse, lastShake;
  int pulses;
  public void onCreate(Bundle state) {
    super.onCreate(state);
    getWindow().getDecorView().setSystemUiVisibility(0);
    web = new WebView(this);
    FrameLayout frame = new FrameLayout(this);
    frame.setBackgroundColor(0xff09111d);
    frame.setFitsSystemWindows(true);
    frame.addView(web);
    setContentView(frame);
    web.setBackgroundColor(0xff09111d);
    WebSettings settings = web.getSettings();
    settings.setAllowFileAccess(false);
    settings.setDomStorageEnabled(true);
    settings.setJavaScriptEnabled(true);
    web.setWebViewClient(new WebViewClient() {
      @Override
      public boolean shouldOverrideUrlLoading(WebView view, WebResourceRequest r) {
        return true;
      }
      @Override
      public WebResourceResponse shouldInterceptRequest(WebView view, WebResourceRequest r) {
        Uri uri = r.getUrl();
        if ("https".equals(uri.getScheme())
            && ("api.open-meteo.com".equals(uri.getHost())
                || "geocoding-api.open-meteo.com".equals(uri.getHost())))
          return null;
        if ("content".equals(uri.getScheme()) || "data".equals(uri.getScheme()))
          return null;
        return new WebResourceResponse("text/plain", "utf-8", null);
      }
    });
    web.setWebChromeClient(new WebChromeClient() {
      @Override
      public boolean onShowFileChooser(
          WebView w, ValueCallback<Uri[]> result, FileChooserParams p) {
        if (files != null)
          files.onReceiveValue(null);
        files = result;
        startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT)
                                   .addCategory(Intent.CATEGORY_OPENABLE)
                                   .setType("*/*")
                                   .putExtra(Intent.EXTRA_ALLOW_MULTIPLE, p.getMode() == FileChooserParams.MODE_OPEN_MULTIPLE),
            12);
        return true;
      }
    });
    web.addJavascriptInterface(new Panel(), "Buddy");
    try (java.util.Scanner in = new java.util.Scanner(getAssets().open("index.html"), "UTF-8")) {
      web.loadDataWithBaseURL(
          "https://deskbuddy.invalid/", in.useDelimiter("\\A").next(), "text/html", "UTF-8", null);
    } catch (Exception e) {
      throw new IllegalStateException(e);
    }
  }
  public void onStart() {
    super.onStart();
    new Thread(() -> Weather.sync(this)).start();
  }
  @Override public void onResume() {
    super.onResume();
    sensors = getSystemService(SensorManager.class);
    Sensor motion = sensors == null ? null : sensors.getDefaultSensor(Sensor.TYPE_ACCELEROMETER);
    if (motion != null)
      sensors.registerListener(this, motion, SensorManager.SENSOR_DELAY_GAME);
  }
  @Override public void onPause() {
    if (sensors != null) sensors.unregisterListener(this);
    pulses = 0;
    super.onPause();
  }
  @Override public void onAccuracyChanged(Sensor sensor, int accuracy) {}
  @Override public void onSensorChanged(SensorEvent event) {
    float x = event.values[0], y = event.values[1], z = event.values[2];
    long now = event.timestamp / 1000000;
    // Three distinct acceleration peaks above roughly 2g.
    if (x*x + y*y + z*z < 400 || now-lastPulse < 120 || now-lastShake < 4500) return;
    if (now-lastPulse > 450) pulses = 0;
    lastPulse = now;
    if (++pulses < 3) return;
    pulses = 0;
    lastShake = now;
    if (!io.isShutdown()) io.execute(() -> Main.post(this, "shake=1"));
  }
  public class Panel {
    @JavascriptInterface
    public void call(int id, String path, String data) {
      if (!path.matches("/(hello|state|personality|live(\\?since=[0-9]{1,10})?|frames|set|update|api/v1/capabilities)") || io.isShutdown())
        return;
      io.execute(() -> {
        String answer = Main.request(Dashboard.this, path, data);
        if (answer != null && path.equals("/state"))
          Widgets.onSnapshot(Dashboard.this, answer);
        runOnUiThread(() -> {
          if (!isDestroyed())
            web.evaluateJavascript("window.finishRequest(" + id + ","
                    + (answer == null ? "null" : JSONObject.quote(answer)) + ")",
                null);
        });
      });
    }
    @JavascriptInterface
    public String nickname() {
      return getSharedPreferences("device", 0).getString("nickname", android.os.Build.MODEL);
    }
    @JavascriptInterface
    public void settings() {
      runOnUiThread(
          () -> startActivity(new Intent(Dashboard.this, Main.class).putExtra("settings", true)));
    }
    @JavascriptInterface
    public void save(String data) {
      if (!data.matches("([0-9a-fA-F]{256}){1,8}"))
        return;
      export = data;
      runOnUiThread(()
                        -> startActivityForResult(new Intent(Intent.ACTION_CREATE_DOCUMENT)
                                                      .setType("text/plain")
                                                      .putExtra(Intent.EXTRA_TITLE, "eyes.hex"),
                            13));
    }
  }
  protected void onActivityResult(int request, int result, Intent data) {
    super.onActivityResult(request, result, data);
    if (request == 12 && files != null) {
      Uri[] selected = null;
      if (result == RESULT_OK && data != null) {
        android.content.ClipData clip = data.getClipData();
        if (clip != null) {
          selected = new Uri[Math.min(8, clip.getItemCount())];
          for (int i = 0; i < selected.length; i++) selected[i] = clip.getItemAt(i).getUri();
        } else if (data.getData() != null)
          selected = new Uri[] {data.getData()};
      }
      files.onReceiveValue(selected);
      files = null;
    }
    if (request == 13 && result == RESULT_OK && data != null && export != null)
      try (java.io.OutputStream out = getContentResolver().openOutputStream(data.getData())) {
        out.write(export.getBytes("UTF-8"));
      } catch (Exception e) {
        Toast.makeText(this, "Couldn't save pack", Toast.LENGTH_SHORT).show();
      }
  }
  public void onDestroy() {
    io.shutdownNow();
    web.destroy();
    super.onDestroy();
  }
}
