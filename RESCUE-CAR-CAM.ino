#include "esp_camera.h"
#include <WiFi.h>
#include <WebServer.h>

const char* ssid     = "RescueCar";
const char* password = "rescue123";

WebServer server(80);

// ── Camera Pins AI Thinker ────────────
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

void initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0       = Y2_GPIO_NUM;
  config.pin_d1       = Y3_GPIO_NUM;
  config.pin_d2       = Y4_GPIO_NUM;
  config.pin_d3       = Y5_GPIO_NUM;
  config.pin_d4       = Y6_GPIO_NUM;
  config.pin_d5       = Y7_GPIO_NUM;
  config.pin_d6       = Y8_GPIO_NUM;
  config.pin_d7       = Y9_GPIO_NUM;
  config.pin_xclk     = XCLK_GPIO_NUM;
  config.pin_pclk     = PCLK_GPIO_NUM;
  config.pin_vsync    = VSYNC_GPIO_NUM;
  config.pin_href     = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn     = PWDN_GPIO_NUM;
  config.pin_reset    = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size   = FRAMESIZE_QVGA;
  config.jpeg_quality = 15;
  config.fb_count     = 1;
  esp_camera_init(&config);
}

// ── Single JPEG snapshot ──────────────
void handleCapture() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Cache-Control", "no-cache");

  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    server.send(500, "text/plain", "Camera error");
    return;
  }
  server.send_P(200, "image/jpeg",
    (const char*)fb->buf, fb->len);
  esp_camera_fb_return(fb);
}

// ── Command handler ───────────────────
// Receives from Flutter → forwards to
// ESP32 DevKit via TX0 (GPIO1)
void handleCmd() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  if (server.hasArg("cmd")) {
    String cmd = server.arg("cmd");
    Serial.println(cmd);  // TX0 → ESP32 DevKit RX0
    server.send(200, "text/plain", "OK:" + cmd);
  } else {
    server.send(400, "text/plain", "NO CMD");
  }
}

void handlePing() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "text/plain", "PONG");
}

void setup() {
  // TX0=GPIO1 → ESP32 DevKit RX0=GPIO3
  // RX0=GPIO3 ← ESP32 DevKit TX0=GPIO1
  Serial.begin(9600);

  initCamera();

  WiFi.softAP(ssid, password);
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/capture", handleCapture);
  server.on("/cmd",     handleCmd);
  server.on("/ping",    handlePing);
  server.begin();
}

void loop() {
  server.handleClient();
}