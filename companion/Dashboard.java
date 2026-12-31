package local.deskbuddy;

import android.app.*;
import android.content.*;
import android.graphics.*;
import android.os.Bundle;
import android.view.*;
import android.widget.*;
import java.util.concurrent.*;
import org.json.*;

public class Dashboard extends Activity {
  final ExecutorService worker = Executors.newSingleThreadExecutor();
  LinearLayout root, controls;
  TextView status;
  final String[] faces =
      "Calm Happy Sad Wink Angry Sleep Dizzy Love Curious Serious Tired Surprise Tiny Puzzled Rings Plus Left Right Up Down Worried Glasses Tears Robot"
          .split(" ");
  int dp(int n) {
    return Math.round(n * getResources().getDisplayMetrics().density);
  }
  TextView text(LinearLayout parent, String s, int size) {
    TextView t = new TextView(this);
    t.setText(s);
    t.setTextSize(size);
    t.setTextColor(0xff163f39);
    t.setPadding(dp(4), dp(10), dp(4), dp(10));
    parent.addView(t);
    return t;
  }
  Button button(LinearLayout parent, String name, Runnable action) {
    Button b = new Button(this);
    b.setText(name);
    b.setAllCaps(false);
    b.setTextColor(0xff123f36);
    b.setBackgroundTintList(android.content.res.ColorStateList.valueOf(0xffcbeedc));
    b.setOnClickListener(v -> action.run());
    parent.addView(b);
    return b;
  }
  LinearLayout row() {
    LinearLayout pair = new LinearLayout(this);
    pair.setOrientation(0);
    controls.addView(pair);
    return pair;
  }
  void half(Button b) {
    b.setLayoutParams(new LinearLayout.LayoutParams(0, dp(58), 1));
  }
  void toggle(LinearLayout pair, String title, JSONArray state, int pin) {
    boolean on = state.optInt(pin) == 1;
    Button b =
        button(pair, title + (on ? " · On" : " · Off"), () -> load(pin + "=" + (on ? 0 : 1)));
    half(b);
    if (!on)
      b.setBackgroundTintList(android.content.res.ColorStateList.valueOf(0xffe4e9e6));
  }
  void slider(String name, String pin, int value, int low, int high) {
    TextView title = text(controls, name + "  " + value, 15);
    SeekBar bar = new SeekBar(this);
    bar.setMin(low);
    bar.setMax(high);
    bar.setProgress(value);
    bar.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
      public void onProgressChanged(SeekBar b, int n, boolean user) {
        title.setText(name + "  " + n);
      }
      public void onStartTrackingTouch(SeekBar b) {}
      public void onStopTrackingTouch(SeekBar b) {
        load(pin + "=" + b.getProgress());
      }
    });
    controls.addView(bar);
  }
  void pick(String title, String[] options, int selected, int pin) {
    button(controls, title + " · " + options[selected],
        ()
            -> new AlertDialog.Builder(this)
                   .setTitle(title)
                   .setSingleChoiceItems(options, selected,
                       (dialog, i) -> {
                         dialog.dismiss();
                         load(pin + "=" + i);
                       })
                   .show());
  }
  void show(JSONArray state, JSONObject info) {
    if (isDestroyed())
      return;
    status.setText("Connected · " + faces[info.optInt("face")]
        + (info.optInt("percent", -1) < 0 ? "" : " · " + info.optInt("percent") + "% battery"));
    controls.removeAllViews();
    LinearLayout modes = row();
    toggle(modes, "Automatic", state, 0);
    toggle(modes, "Idle faces", state, 15);
    button(controls, "One minute between idle faces", () -> load("0=1&15=1&idle=60&9=0&10=0&39=1"));
    slider("Idle seconds", "idle", info.optInt("seconds", 60), 15, 900);
    pick("Expression", faces, info.optInt("face"), 3);
    pick("Screen",
        new String[] {"Face", "Clock", "Message", "Status", "Weather", "Timer", "Music", "Alert"},
        state.optInt(9), 9);
    LinearLayout lights = row();
    toggle(lights, "Heart", state, 2);
    toggle(lights, "LED", state, 1);
    LinearLayout extras = row();
    toggle(extras, "Music", state, 16);
    toggle(extras, "Sleep", state, 10);
    slider("Brightness", "4", state.optInt(4), 1, 255);
    slider("Animation speed", "13", state.optInt(13), 1, 10);
    if (state.optInt(18) == 1)
      button(controls, "Use my phone name for connected BLE device",
          () -> load("bleName=" + Main.encodedName(this)));
    text(controls,
        "Changes sync to your linked Blynk device over Wi-Fi. Tap Refresh to see the latest face.",
        14);
  }
  void load(String data) {
    status.setText("Connecting…");
    worker.execute(() -> {
      try {
        if (data != null && !Main.post(this, data))
          throw new Exception();
        JSONArray state = new JSONArray(Main.request(this, "/state", null));
        JSONObject info = new JSONObject(Main.request(this, "/personality", null));
        runOnUiThread(() -> show(state, info));
      } catch (Exception e) {
        runOnUiThread(() -> status.setText("Offline · check Wi-Fi, IP, key and firmware"));
      }
    });
  }
  public void onCreate(Bundle b) {
    super.onCreate(b);
    ScrollView scroll = new ScrollView(this);
    root = new LinearLayout(this);
    root.setOrientation(1);
    root.setBackgroundColor(0xfff7faf6);
    root.setPadding(dp(18), dp(42), dp(18), dp(48));
    scroll.addView(root);
    setContentView(scroll);
    text(root, "Desk Buddy", 28).setTypeface(Typeface.DEFAULT_BOLD);
    status = text(root, "Connecting…", 16);
    LinearLayout actions = new LinearLayout(this);
    root.addView(actions);
    half(button(actions, "Refresh", () -> load(null)));
    half(button(actions, "Connection settings", this::finish));
    controls = new LinearLayout(this);
    controls.setOrientation(1);
    root.addView(controls);
  }
  public void onStart() {
    super.onStart();
    worker.execute(() -> Main.hello(this));
    load(null);
  }
  public void onDestroy() {
    worker.shutdownNow();
    super.onDestroy();
  }
}
