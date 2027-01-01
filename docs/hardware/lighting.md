# Lights

A build can have zero to eight lights. Each one is an on/off output with its own pin, name and role. There is no dimming or colour selection: a two-pin multicolour LED changes colour by itself.

```cpp
struct Light { const char *id, *name; int8_t pin; bool activeHigh; Role role; };
```

| Field | Meaning |
|---|---|
| `id` | Short, unique name used by the API. Up to 16 lowercase letters, digits, `_` or `-`. |
| `name` | Label in the picker and dashboard, up to 20 characters |
| `pin` | See [usable pins](wiring.md#which-gpio-can-i-use) |
| `activeHigh` | `false` if the light is on when the pin is low |
| `role` | How the light behaves while switched on |

| Role | When switched on |
|---|---|
| `heart` | On, and winks with the heart-eyes face |
| `ambient` | On, and winks with the happy face |
| `focus` | Lit only during a running focus session |
| `notification` | Lit only while an alert is showing |
| `decorative` | On |

Winks happen only with the **Individual** preset in Style. Switching a heart or ambient light from Home, the picker or `light.<id>` selects a steady preset, as in 0.7.

Sleep turns every light off. Switching a light off always wins over its role.

## No lights

Use `minimal`, or leave `.lights` out of your own profile. No light pin is configured or written, the picker and dashboard hide light controls, and everything else works normally.

## Add a light

Add an entry to the list in your [own profile](profiles.md#make-your-own) and compile. The picker, dashboard and API pick it up. No personality code changes.

## Older clients

Blynk, the 0.7 app and pins V1, V2 and V38 know only the first `heart` and first `ambient` light. Other lights appear in the 0.8 dashboard and the [API](../api/capabilities.md#control-lights). "All off" in an older app leaves them on.
