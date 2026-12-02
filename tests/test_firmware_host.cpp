#include <array>
#include <cstdlib>
#include <iostream>
#include <string>
#include <Arduino.h>
#include <Wire.h>

unsigned long mockMillis = 0;
std::array<int, 40> mockPinLevels{};
MockSerial Serial;
TwoWire Wire;

#include "../../sketch.ino"

namespace {
int failures = 0;

void check(bool condition, const std::string& name) {
  if (condition) {
    std::cout << "OK  " << name << '\n';
  } else {
    std::cout << "FAIL " << name << '\n';
    ++failures;
  }
}

void resetFirmwareState() {
  mockMillis = 0;
  mockPinLevels.fill(HIGH);
  Serial.clear();
  limparGrid();
  estadoAtual = TELA_INICIAL;
  score = 0;
  linhasTotais = 0;
  nivel = 0;
  intervaloQueda = QUEDA_INICIAL;
  btnLeft = {BTN_LEFT, HIGH, HIGH, 0, false};
  btnRight = {BTN_RIGHT, HIGH, HIGH, 0, false};
  btnRotate = {BTN_ROTATE, HIGH, HIGH, 0, false};
  btnDown = {BTN_DOWN, HIGH, HIGH, 0, false};
}

void loadPiece(uint8_t type, int8_t x, int8_t y) {
  pecaAtual.tipo = type;
  pecaAtual.x = x;
  pecaAtual.y = y;
  copiarForma(PECAS[type]);
}

void test_start_transition() {
  resetFirmwareState();
  setup();
  mockMillis = 3000;
  loop();
  check(estadoAtual == JOGANDO &&
        Serial.str().find("FSM: TELA_INICIAL -> JOGANDO") != std::string::npos,
        "start transitions from splash screen into game");
}

void test_collision_boundaries() {
  resetFirmwareState();
  loadPiece(1, 3, 0);
  check(!verificarColisao(3, 0, pecaAtual.forma) &&
        verificarColisao(-2, 0, pecaAtual.forma) &&
        verificarColisao(8, 0, pecaAtual.forma) &&
        verificarColisao(3, 19, pecaAtual.forma),
        "firmware collision logic checks spawn, walls, and floor");
}

void test_debounce_one_event() {
  resetFirmwareState();
  Botao b{BTN_LEFT, HIGH, HIGH, 0, false};
  mockPinLevels[BTN_LEFT] = LOW;
  atualizarBotao(b);
  mockMillis = 49;
  atualizarBotao(b);
  const bool noEarlyEvent = !b.eventoPressionado;
  mockMillis = 50;
  atualizarBotao(b);
  const bool onePress = b.eventoPressionado;
  atualizarBotao(b);
  check(noEarlyEvent && onePress && !b.eventoPressionado,
        "50 ms debounce emits one event for a press");
}

void test_input_moves_piece() {
  resetFirmwareState();
  loadPiece(1, 3, 0);
  btnLeft.eventoPressionado = true;
  processarControles();
  const bool moved = pecaAtual.x == 2;
  pecaAtual.x = -1;
  btnLeft.eventoPressionado = true;
  processarControles();
  check(moved && pecaAtual.x == -1 &&
        Serial.str().find("ESQUERDA") != std::string::npos,
        "left input moves piece and is blocked at wall");
}

void test_clear_lines_and_score() {
  resetFirmwareState();
  loadPiece(0, 3, 18);
  for (int x = 0; x < GRID_COLS; ++x) {
    if (x < 3 || x > 6) grid[19][x] = 1;
  }
  tentarDescer();
  check(grid[19][3] == 0 && linhasTotais == 1 && score == 100 &&
        Serial.str().find("Linha removida: 19") != std::string::npos,
        "firmware fixes piece, clears a line, and awards score");
}

void test_score_table_and_level_cap() {
  resetFirmwareState();
  const int expected[] = {0, 100, 300, 500, 800};
  bool correct = true;
  for (int lines = 1; lines <= 4; ++lines) {
    score = 0;
    linhasTotais = 0;
    nivel = 0;
    atualizarPontuacao(lines);
    correct = correct && score == static_cast<unsigned long>(expected[lines]);
  }
  linhasTotais = 100;
  nivel = 0;
  atualizarNivel();
  check(correct && intervaloQueda == 150,
        "score table awards 100/300/500/800 and speed has a 150 ms floor");
}

void test_game_over_on_blocked_spawn() {
  resetFirmwareState();
  for (int y = 0; y < 2; ++y) {
    for (int x = 0; x < GRID_COLS; ++x) grid[y][x] = 1;
  }
  proximoTipo = 1;
  criarNovaPeca();
  check(estadoAtual == GAME_OVER &&
        Serial.str().find("===== GAME OVER =====") != std::string::npos,
        "blocked spawn enters game over");
}
}

int main() {
  test_start_transition();
  test_collision_boundaries();
  test_debounce_one_event();
  test_input_moves_piece();
  test_clear_lines_and_score();
  test_score_table_and_level_cap();
  test_game_over_on_blocked_spawn();
  std::cout << "\n" << (7 - failures) << "/7 firmware host tests passing\n";
  return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
