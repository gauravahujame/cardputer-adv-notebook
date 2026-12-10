# Networking

ESP32-S3 supplies 2.4 GHz Wi-Fi and BLE. The diagnostics app starts an asynchronous `WiFi.scanNetworks(true, false, false, 500)` only when W is pressed and polls `scanComplete()` in the input loop. A failed scan is shown without stopping the UI. It stores no credentials and makes no connection. Keep future connection and DNS work off the input loop or bounded so keyboard and rendering remain responsive.
