# Capability API

Added in 0.8. It tells a client what the device has. Clients should build their controls from it.

`GET /api/v1/capabilities` uses the same authentication as the rest of the local API: user `buddy` with the device key over HTTP Basic, or the browser's pairing cookie. Without it the reply is `401`.

```json
{
  "api_version": 1,
  "firmware": "0.8",
  "device_id": "buddy-a1b2c3",
  "hardware_profile": "prototype",
  "board": "esp32c3-supermini",
  "capabilities": {
    "display": {"state": "available", "available": true, "driver": "ssd1306", "width": 128, "height": 64},
    "touch": {"state": "configured", "configured": true},
    "lighting": {"channels": [
      {"id": "heart", "name": "Heart LED", "role": "heart", "output": "switch", "state": "configured", "enabled": true, "lit": true}
    ]},
    "battery_monitor": {"state": "unavailable", "available": false, "percent": null, "millivolts": null},
    "media_keys": {"available": true},
    "cloud": {"compiled": true}
  }
}
```

- States are defined in [optional parts](../hardware/optional-components.md#states).
- `enabled` is the light's switch. `lit` is its output now, after [roles](../hardware/lighting.md), sleep and winks. Neither proves that a light is connected.
- A disabled display has a `null` driver and zero size. Without lights, `channels` is empty. Unknown battery values are `null`.
- `cloud.compiled` says whether Blynk is in the build, not whether it is connected.
- Ignore fields you do not recognise. Breaking changes will use a new path.

## Notice changes

`GET /personality` contains `"api": 1` and a number, `hw`. Fetch the capabilities again when `hw` changes. If `api` is missing, the firmware is 0.7 or older: assume an OLED, touch, heart and colour lights.

`GET /live` has two extra elements at the end, at index 14 and 15: bit masks of lit and enabled lights. Bit 0 is the first channel.

## Control lights

`POST /set` with header `X-Buddy: 1` and a form body:

| Field | Value | Effect |
|---|---|---|
| `light.<id>` | `0` or `1` | Switch one light |
| `lights` | `0` or `1` | Switch every light |

An unknown light or any other value returns `400`, and nothing in the request is applied.

```bash
curl -u "buddy:$BUDDY_KEY" -H "X-Buddy: 1" -d "light.heart=1" "http://$BUDDY_IP/set"
```

The numbered fields still work and are listed in the [pin table](../blynk.md). Traffic is unencrypted, so use a trusted network.
