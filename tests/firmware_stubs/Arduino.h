#pragma once
#include <array>
#include <cstdint>
#include <sstream>
#include <string>

using uint8_t = std::uint8_t;
using uint16_t = std::uint16_t;
using uint32_t = std::uint32_t;
using int8_t = std::int8_t;
using byte = std::uint8_t;

constexpr int HIGH = 1;
constexpr int LOW = 0;
constexpr int INPUT_PULLUP = 2;

extern unsigned long mockMillis;
extern std::array<int, 40> mockPinLevels;
inline unsigned long millis() { return mockMillis; }
inline unsigned long micros() { return mockMillis * 1000UL; }
inline void pinMode(uint8_t, int) {}
inline int digitalRead(uint8_t pin) { return mockPinLevels.at(pin); }
inline void randomSeed(unsigned long) {}
inline long random(long minValue, long maxValue) {
  static long nextValue = 0;
  const long result = minValue + nextValue++ % (maxValue - minValue);
  return result;
}

struct MockSerial {
  std::ostringstream output;
  void begin(unsigned long) {}
  template <typename T> void print(const T& value) { output << value; }
  template <typename T> void println(const T& value) { output << value << '\n'; }
  void println() { output << '\n'; }
  std::string str() const { return output.str(); }
  void clear() { output.str(""); output.clear(); }
};
extern MockSerial Serial;
