#include <WiFi.h>
#include <HTTPClient.h>
#include "driver/i2s.h"

#define I2S_DOUT 13
#define I2S_BCLK 14
#define I2S_LRC  15

const char* ssid = "Doni";
const char* password = "Thambu2005";
const char* audio_url = "http://192.168.1.4:8000/0001.wav";

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");

  // I2S setup
  i2s_config_t config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = 22050,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_I2S,
    .intr_alloc_flags = 0,
    .dma_buf_count = 4,
    .dma_buf_len = 128
  };

  i2s_pin_config_t pins = {
    .bck_io_num = I2S_BCLK,
    .ws_io_num = I2S_LRC,
    .data_out_num = I2S_DOUT,
    .data_in_num = I2S_PIN_NO_CHANGE
  };

  i2s_driver_install(I2S_NUM_0, &config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pins);

  // HTTP stream
  HTTPClient http;
  http.begin(audio_url);

  int httpCode = http.GET();

  if (httpCode == 200) {
    Serial.println("Streaming audio...");

    WiFiClient *stream = http.getStreamPtr();
    uint8_t buffer[512];

    while (http.connected()) {
      int len = stream->readBytes(buffer, sizeof(buffer));

      if (len > 0) {
        size_t written;
        i2s_write(I2S_NUM_0, buffer, len, &written, portMAX_DELAY);
      }
    }
  } else {
    Serial.println("HTTP failed");
  }

  http.end();
}

void loop() {
}
