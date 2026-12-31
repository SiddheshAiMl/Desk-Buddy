package local.deskbuddy;
import android.app.job.*;
import android.content.*;
import org.json.JSONObject;
import java.net.*;

public class Weather extends JobService {
  static void schedule(Context c) {
    JobScheduler jobs = c.getSystemService(JobScheduler.class);
    if (jobs.getPendingJob(37) == null)
      jobs.schedule(new JobInfo.Builder(37, new ComponentName(c, Weather.class))
                        .setRequiredNetworkType(JobInfo.NETWORK_TYPE_ANY)
                        .setPeriodic(1800000L)
                        .setPersisted(true)
                        .build());
  }
  public boolean onStartJob(JobParameters job) {
    new Thread(() -> {
      sync(this);
      jobFinished(job, false);
    }).start();
    return true;
  }
  public boolean onStopJob(JobParameters job) {
    return true;
  }
  static synchronized void sync(Context c) {
    try {
      JSONObject state = new JSONObject(Main.request(c, "/personality", null));
      long age = System.currentTimeMillis() / 1000 - state.optLong("observed");
      if (age >= 0 && age < 1700 && !state.optString("temp").isEmpty())
        return;
      String city = state.optString("city");
      if (city.isEmpty()) {
        String old = c.getSharedPreferences("device", 0).getString("city", "");
        if (old.isEmpty())
          return;
        city = "Saved city|" + old;
        Main.post(c, "city=" + android.net.Uri.encode(city));
      }
      String coords = city.substring(city.indexOf('|') + 1);
      if (!coords.matches("-?[0-9]+(\\.[0-9]+)?,-?[0-9]+(\\.[0-9]+)?"))
        return;
      String[] p = coords.split(",");
      URLConnection link = new URL("https://api.open-meteo.com/v1/forecast?latitude=" + p[0]
          + "&longitude=" + p[1] + "&current=temperature_2m,weather_code")
                               .openConnection();
      link.setConnectTimeout(4500);
      link.setReadTimeout(4500);
      try (java.util.Scanner scanner = new java.util.Scanner(link.getInputStream(), "UTF-8")) {
        JSONObject now =
            new JSONObject(scanner.useDelimiter("\\A").next()).getJSONObject("current");
        int n = now.getInt("weather_code");
        String sky = n == 0 ? "Clear"
            : n <= 3        ? "Cloudy"
            : n <= 48       ? "Fog"
            : n < 60        ? "Drizzle"
            : n < 70        ? "Rain"
            : n < 80        ? "Snow"
            : n < 85        ? "Showers"
            : n < 90        ? "Snow"
                            : "Storm";
        Main.post(c, "23=" + now.getDouble("temperature_2m") + "&24=" + sky);
      }
    } catch (Exception e) {
      android.util.Log.w("DeskBuddy", "Weather refresh deferred");
    }
  }
}
