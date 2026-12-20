# Xiaomi camera for the Xiaomi Pad 8 Pro (piano)

| | |
| --- | --- |
| Path | `vendor/xiaomi/piano-xiaomi-camera` |
| Optional | yes |
| From | HyperOS 4 Global `OS4.0.1.0.XPYMIXM`, MiuiCamera 6.6.001050.1 |

Stock MiuiCamera and its libraries. The device tree includes `miuicamera.mk`.

`tools/patch-camera.py` makes the APK from the stock one. It edits only the
manifest: the camera can rotate and resize, and Firebase crash reports, push
messages, Google telemetry uploads and the advertising ID permission are
removed. `miuicamera.mk` turns Xiaomi usage tracking off.

The camera keeps Internet access, because its online features are not safe to
run without it. Online effects and Xiaomi cloud settings can still connect.

To update, change `STOCK_SHA256` in the tool, then:

```sh
python3 tools/patch-camera.py stock.apk MiuiCamera.apk
split -b 90m -d -a 1 MiuiCamera.apk MiuiCamera.apk.part
python3 tools/selfcheck.py stock.apk
```
