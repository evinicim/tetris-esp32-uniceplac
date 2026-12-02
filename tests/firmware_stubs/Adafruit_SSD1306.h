#pragma once
#include <cstdint>
#include <string>

constexpr int SSD1306_SWITCHCAPVCC = 0;
constexpr int SSD1306_WHITE = 1;

class Adafruit_SSD1306 {
 public:
  Adafruit_SSD1306(int, int, void*, int) {}
  bool begin(int, int) { return true; }
  void clearDisplay() {}
  void display() {}
  void drawRect(int, int, int, int, int) {}
  void fillRect(int, int, int, int, int) {}
  void setCursor(int, int) {}
  void setTextColor(int) {}
  void setTextSize(int) {}
  template <typename T> void print(const T&) {}
  template <typename T> void println(const T&) {}
  void println() {}
};
