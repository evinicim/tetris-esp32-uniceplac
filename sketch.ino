#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// =====================================================
// DISPLAY
// =====================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// =====================================================
// BOTÕES
// =====================================================

const uint8_t BTN_LEFT   = 32;
const uint8_t BTN_RIGHT  = 33;
const uint8_t BTN_ROTATE = 25;
const uint8_t BTN_DOWN   = 26;

const unsigned long DEBOUNCE_MS = 50;

struct Botao {
  uint8_t pin;
  bool leituraAnterior;
  bool estadoEstavel;
  unsigned long ultimaMudanca;
  bool eventoPressionado;
};

Botao btnLeft   = {BTN_LEFT, HIGH, HIGH, 0, false};
Botao btnRight  = {BTN_RIGHT, HIGH, HIGH, 0, false};
Botao btnRotate = {BTN_ROTATE, HIGH, HIGH, 0, false};
Botao btnDown   = {BTN_DOWN, HIGH, HIGH, 0, false};

// =====================================================
// GRID
// =====================================================

const int GRID_ROWS = 20;
const int GRID_COLS = 10;

uint8_t grid[GRID_ROWS][GRID_COLS];

const uint8_t CELL_SIZE = 3;
const uint8_t GRID_X = 1;
const uint8_t GRID_Y = 2;

// =====================================================
// FSM
// =====================================================

enum EstadoJogo {
  TELA_INICIAL,
  JOGANDO,
  GAME_OVER
};

EstadoJogo estadoAtual = TELA_INICIAL;

unsigned long inicioEstado = 0;

// =====================================================
// TETROMINÓ
// =====================================================

struct Tetromino {
  int8_t x;
  int8_t y;
  uint8_t tipo;
  uint8_t forma[4][4];
};

Tetromino pecaAtual;

uint8_t proximoTipo = 0;

// =====================================================
// 7 TETROMINÓS
// =====================================================

// 0 = I
// 1 = O
// 2 = T
// 3 = S
// 4 = Z
// 5 = J
// 6 = L

const uint8_t PECAS[7][4][4] = {

  // I
  {
    {0, 0, 0, 0},
    {1, 1, 1, 1},
    {0, 0, 0, 0},
    {0, 0, 0, 0}
  },

  // O
  {
    {0, 1, 1, 0},
    {0, 1, 1, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}
  },

  // T
  {
    {0, 0, 0, 0},
    {1, 1, 1, 0},
    {0, 1, 0, 0},
    {0, 0, 0, 0}
  },

  // S
  {
    {0, 0, 0, 0},
    {0, 1, 1, 0},
    {1, 1, 0, 0},
    {0, 0, 0, 0}
  },

  // Z
  {
    {0, 0, 0, 0},
    {1, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 0, 0}
  },

  // J
  {
    {0, 0, 0, 0},
    {1, 1, 1, 0},
    {0, 0, 1, 0},
    {0, 0, 0, 0}
  },

  // L
  {
    {0, 0, 0, 0},
    {1, 1, 1, 0},
    {1, 0, 0, 0},
    {0, 0, 0, 0}
  }
};

// =====================================================
// PONTUAÇÃO / NÍVEL
// =====================================================

unsigned long score = 0;

uint16_t linhasTotais = 0;

uint8_t nivel = 0;

// =====================================================
// TEMPORIZAÇÃO
// =====================================================

unsigned long ultimaQueda = 0;

const unsigned long QUEDA_INICIAL = 700;
const unsigned long SOFT_DROP_MS = 80;

unsigned long intervaloQueda = QUEDA_INICIAL;

// Protótipos explícitos: permitem compilar o mesmo firmware em testes C++
// de host, além da geração automática de protótipos feita pela Arduino IDE.
void setup();
void loop();
void executarTelaInicial();
void executarJogo();
void executarGameOver();
void iniciarPartida();
void atualizarBotoes();
void atualizarBotao(Botao &botao);
bool botaoMantido(const Botao &botao);
bool algumBotaoPressionado();
void processarControles();
void atualizarQueda();
void tentarDescer();
void criarNovaPeca();
void finalizarJogo();
void fixarPeca();
int removerLinhasCompletas();
void atualizarPontuacao(int linhasRemovidas);
void atualizarNivel();
bool verificarColisao(int novoX, int novoY, const uint8_t forma[4][4]);
void rotacionarPeca();
void copiarForma(const uint8_t forma[4][4]);
void limparGrid();
char nomePeca(uint8_t tipo);
void desenharTelaInicial();
void desenharGameOver();
void renderizarJogo();
void desenharBorda();
void desenharGrid();
void desenharPecaAtual();
void desenharPreview(uint8_t tipo, int startX, int startY);
void desenharBloco(int gridX, int gridY);

// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("==============================");
  Serial.println("TETRIS - UNICEPLAC");
  Serial.println("AULA 1 + 2 + 3");
  Serial.println("==============================");

  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_ROTATE, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);

  Wire.begin(21, 22);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {

    Serial.println("ERRO AO INICIAR OLED");

    while (true) {
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  randomSeed(micros());

  limparGrid();

  estadoAtual = TELA_INICIAL;
  inicioEstado = millis();

  Serial.println("Sistema iniciado.");
}

// =====================================================
// LOOP
// =====================================================

void loop() {

  atualizarBotoes();

  switch (estadoAtual) {

    case TELA_INICIAL:
      executarTelaInicial();
      break;

    case JOGANDO:
      executarJogo();
      break;

    case GAME_OVER:
      executarGameOver();
      break;
  }
}

// =====================================================
// FSM - TELA INICIAL
// =====================================================

void executarTelaInicial() {

  desenharTelaInicial();

  if (
    millis() - inicioEstado >= 3000 ||
    algumBotaoPressionado()
  ) {

    iniciarPartida();

    Serial.println(
      "FSM: TELA_INICIAL -> JOGANDO"
    );
  }
}

// =====================================================
// FSM - JOGANDO
// =====================================================

void executarJogo() {

  processarControles();

  atualizarQueda();

  if (estadoAtual == JOGANDO) {
    renderizarJogo();
  }
}

// =====================================================
// FSM - GAME OVER
// =====================================================

void executarGameOver() {

  desenharGameOver();

  if (algumBotaoPressionado()) {

    Serial.println(
      "FSM: GAME_OVER -> JOGANDO"
    );

    iniciarPartida();
  }
}

// =====================================================
// INICIAR NOVA PARTIDA
// =====================================================

void iniciarPartida() {

  limparGrid();

  score = 0;

  linhasTotais = 0;

  nivel = 0;

  intervaloQueda = QUEDA_INICIAL;

  proximoTipo = random(0, 7);

  estadoAtual = JOGANDO;

  criarNovaPeca();

  ultimaQueda = millis();

  Serial.println("Nova partida iniciada.");
}

// =====================================================
// BOTÕES
// =====================================================

void atualizarBotoes() {

  atualizarBotao(btnLeft);
  atualizarBotao(btnRight);
  atualizarBotao(btnRotate);
  atualizarBotao(btnDown);
}

// =====================================================
// DEBOUNCE 50 ms
// =====================================================

void atualizarBotao(Botao &botao) {

  bool leitura = digitalRead(botao.pin);

  botao.eventoPressionado = false;

  if (leitura != botao.leituraAnterior) {

    botao.ultimaMudanca = millis();

    botao.leituraAnterior = leitura;
  }

  if (
    millis() - botao.ultimaMudanca
      >= DEBOUNCE_MS
  ) {

    if (
      leitura != botao.estadoEstavel
    ) {

      botao.estadoEstavel = leitura;

      if (
        botao.estadoEstavel == LOW
      ) {

        botao.eventoPressionado = true;
      }
    }
  }
}

// =====================================================
// BOTÃO MANTIDO
// =====================================================

bool botaoMantido(
  const Botao &botao
) {

  return botao.estadoEstavel == LOW;
}

// =====================================================
// ALGUM BOTÃO FOI PRESSIONADO?
// =====================================================

bool algumBotaoPressionado() {

  return
    btnLeft.eventoPressionado ||
    btnRight.eventoPressionado ||
    btnRotate.eventoPressionado ||
    btnDown.eventoPressionado;
}

// =====================================================
// CONTROLES
// =====================================================

void processarControles() {

  // ESQUERDA

  if (btnLeft.eventoPressionado) {

    if (!verificarColisao(
          pecaAtual.x - 1,
          pecaAtual.y,
          pecaAtual.forma
        )) {

      pecaAtual.x--;

      Serial.println("ESQUERDA");
    }
  }

  // DIREITA

  if (btnRight.eventoPressionado) {

    if (!verificarColisao(
          pecaAtual.x + 1,
          pecaAtual.y,
          pecaAtual.forma
        )) {

      pecaAtual.x++;

      Serial.println("DIREITA");
    }
  }

  // GIRAR

  if (btnRotate.eventoPressionado) {

    rotacionarPeca();

    Serial.println("GIRAR");
  }

  // SOFT DROP

  if (btnDown.eventoPressionado) {

    tentarDescer();

    ultimaQueda = millis();

    Serial.println("DESCER");
  }
}

// =====================================================
// QUEDA AUTOMÁTICA
// =====================================================

void atualizarQueda() {

  unsigned long intervaloAtual;

  if (botaoMantido(btnDown)) {

    intervaloAtual = SOFT_DROP_MS;

  } else {

    intervaloAtual = intervaloQueda;
  }

  if (
    millis() - ultimaQueda
      >= intervaloAtual
  ) {

    ultimaQueda = millis();

    tentarDescer();
  }
}

// =====================================================
// TENTAR DESCER
// =====================================================

void tentarDescer() {

  if (!verificarColisao(
        pecaAtual.x,
        pecaAtual.y + 1,
        pecaAtual.forma
      )) {

    pecaAtual.y++;

    return;
  }

  // A peça não consegue descer:
  // fixa no grid.

  fixarPeca();

  // AULA 3:
  // verificar linhas completas.

  int linhasRemovidas =
    removerLinhasCompletas();

  if (linhasRemovidas > 0) {

    atualizarPontuacao(
      linhasRemovidas
    );
  }

  criarNovaPeca();
}

// =====================================================
// CRIAR NOVA PEÇA
// =====================================================

void criarNovaPeca() {

  pecaAtual.tipo = proximoTipo;

  // Já sorteia a próxima peça.
  proximoTipo = random(0, 7);

  pecaAtual.x = 3;

  pecaAtual.y = 0;

  for (int y = 0; y < 4; y++) {

    for (int x = 0; x < 4; x++) {

      pecaAtual.forma[y][x] =
        PECAS[pecaAtual.tipo][y][x];
    }
  }

  // Se a peça já nasce colidindo,
  // não há espaço no topo.

  if (
    verificarColisao(
      pecaAtual.x,
      pecaAtual.y,
      pecaAtual.forma
    )
  ) {

    finalizarJogo();

    return;
  }

  Serial.print("Nova peca: ");
  Serial.println(
    nomePeca(pecaAtual.tipo)
  );
}

// =====================================================
// GAME OVER
// =====================================================

void finalizarJogo() {

  estadoAtual = GAME_OVER;

  Serial.println();
  Serial.println("===== GAME OVER =====");

  Serial.print("Score final: ");
  Serial.println(score);

  Serial.print("Linhas: ");
  Serial.println(linhasTotais);
}

// =====================================================
// FIXAR PEÇA
// =====================================================

void fixarPeca() {

  for (int y = 0; y < 4; y++) {

    for (int x = 0; x < 4; x++) {

      if (
        pecaAtual.forma[y][x] == 0
      ) {

        continue;
      }

      int gridX =
        pecaAtual.x + x;

      int gridY =
        pecaAtual.y + y;

      if (
        gridX >= 0 &&
        gridX < GRID_COLS &&
        gridY >= 0 &&
        gridY < GRID_ROWS
      ) {

        grid[gridY][gridX] = 1;
      }
    }
  }

  Serial.println("Peca fixada.");
}

// =====================================================
// AULA 3
// DETECTAR E REMOVER LINHAS
// =====================================================

int removerLinhasCompletas() {

  int removidas = 0;

  // Começa pela parte inferior
  // do tabuleiro.

  for (
    int y = GRID_ROWS - 1;
    y >= 0;
    y--
  ) {

    bool linhaCompleta = true;

    // Verifica se todos os blocos
    // da linha estão preenchidos.

    for (
      int x = 0;
      x < GRID_COLS;
      x++
    ) {

      if (grid[y][x] == 0) {

        linhaCompleta = false;

        break;
      }
    }

    if (!linhaCompleta) {

      continue;
    }

    removidas++;

    Serial.print(
      "Linha removida: "
    );

    Serial.println(y);

    // Desce tudo que estava acima.

    for (
      int linha = y;
      linha > 0;
      linha--
    ) {

      for (
        int x = 0;
        x < GRID_COLS;
        x++
      ) {

        grid[linha][x] =
          grid[linha - 1][x];
      }
    }

    // Limpa a primeira linha.

    for (
      int x = 0;
      x < GRID_COLS;
      x++
    ) {

      grid[0][x] = 0;
    }

    // Verifica novamente a mesma
    // posição depois da descida.

    y++;
  }

  return removidas;
}

// =====================================================
// AULA 3
// SISTEMA DE PONTUAÇÃO
// =====================================================

void atualizarPontuacao(
  int linhasRemovidas
) {

  const unsigned int pontos[5] = {
    0,
    100,
    300,
    500,
    800
  };

  if (
    linhasRemovidas >= 1 &&
    linhasRemovidas <= 4
  ) {

    score += pontos[linhasRemovidas];
  }

  linhasTotais += linhasRemovidas;

  atualizarNivel();

  Serial.print("Score: ");
  Serial.println(score);

  Serial.print("Linhas: ");
  Serial.println(linhasTotais);

  Serial.print("Nivel: ");
  Serial.println(nivel);
}

// =====================================================
// AULA 3
// VELOCIDADE PROGRESSIVA
// =====================================================

void atualizarNivel() {

  uint8_t novoNivel =
    linhasTotais / 10;

  if (novoNivel == nivel) {

    return;
  }

  nivel = novoNivel;

  long novoIntervalo =
    QUEDA_INICIAL -
    ((long)nivel * 80);

  if (novoIntervalo < 150) {

    novoIntervalo = 150;
  }

  intervaloQueda =
    (unsigned long)novoIntervalo;

  Serial.print(
    "Nova velocidade: "
  );

  Serial.print(intervaloQueda);

  Serial.println(" ms");
}

// =====================================================
// COLISÃO
// =====================================================

bool verificarColisao(
  int novoX,
  int novoY,
  const uint8_t forma[4][4]
) {

  for (int y = 0; y < 4; y++) {

    for (int x = 0; x < 4; x++) {

      if (forma[y][x] == 0) {

        continue;
      }

      int gridX =
        novoX + x;

      int gridY =
        novoY + y;

      // Paredes laterais

      if (
        gridX < 0 ||
        gridX >= GRID_COLS
      ) {

        return true;
      }

      // Chão

      if (
        gridY >= GRID_ROWS
      ) {

        return true;
      }

      // Bloco existente

      if (
        gridY >= 0 &&
        grid[gridY][gridX]
      ) {

        return true;
      }
    }
  }

  return false;
}

// =====================================================
// ROTAÇÃO
// =====================================================

void rotacionarPeca() {

  // O quadrado não precisa girar.

  if (pecaAtual.tipo == 1) {

    return;
  }

  uint8_t rotacionada[4][4] = {};

  for (int y = 0; y < 4; y++) {

    for (int x = 0; x < 4; x++) {

      rotacionada[y][x] =
        pecaAtual.forma[3 - x][y];
    }
  }

  // Tenta girar normalmente.

  if (!verificarColisao(
        pecaAtual.x,
        pecaAtual.y,
        rotacionada
      )) {

    copiarForma(rotacionada);

    return;
  }

  // Pequeno wall kick:
  // tenta uma posição à esquerda.

  if (!verificarColisao(
        pecaAtual.x - 1,
        pecaAtual.y,
        rotacionada
      )) {

    pecaAtual.x--;

    copiarForma(rotacionada);

    return;
  }

  // Depois uma à direita.

  if (!verificarColisao(
        pecaAtual.x + 1,
        pecaAtual.y,
        rotacionada
      )) {

    pecaAtual.x++;

    copiarForma(rotacionada);
  }
}

// =====================================================
// COPIAR FORMA
// =====================================================

void copiarForma(
  const uint8_t forma[4][4]
) {

  for (int y = 0; y < 4; y++) {

    for (int x = 0; x < 4; x++) {

      pecaAtual.forma[y][x] =
        forma[y][x];
    }
  }
}

// =====================================================
// LIMPAR GRID
// =====================================================

void limparGrid() {

  for (
    int y = 0;
    y < GRID_ROWS;
    y++
  ) {

    for (
      int x = 0;
      x < GRID_COLS;
      x++
    ) {

      grid[y][x] = 0;
    }
  }
}

// =====================================================
// NOME DA PEÇA
// =====================================================

char nomePeca(uint8_t tipo) {

  const char nomes[7] = {
    'I',
    'O',
    'T',
    'S',
    'Z',
    'J',
    'L'
  };

  return nomes[tipo];
}

// =====================================================
// TELA INICIAL
// =====================================================

void desenharTelaInicial() {

  display.clearDisplay();

  display.setTextColor(
    SSD1306_WHITE
  );

  display.setTextSize(2);

  display.setCursor(28, 2);

  display.println("TETRIS");

  display.setTextSize(1);

  display.setCursor(34, 22);

  display.println("UNICEPLAC");

  display.setCursor(20, 38);

  display.println(
    "Projeto Integrador"
  );

  display.setCursor(14, 52);

  display.println(
    "Pressione um botao"
  );

  display.display();
}

// =====================================================
// RENDERIZAÇÃO DO JOGO
// =====================================================

void renderizarJogo() {

  display.clearDisplay();

  desenharBorda();

  desenharGrid();

  desenharPecaAtual();

  display.setTextSize(1);

  display.setTextColor(
    SSD1306_WHITE
  );

  // ----------------------------
  // Informações
  // ----------------------------

  display.setCursor(36, 2);

  display.println("TETRIS");

  display.setCursor(36, 14);

  display.print("S:");

  display.println(score);

  display.setCursor(36, 24);

  display.print("L:");

  display.println(linhasTotais);

  display.setCursor(36, 34);

  display.print("N:");

  display.println(nivel);

  display.setCursor(36, 46);

  display.print("NEXT:");

  desenharPreview(
    proximoTipo,
    75,
    45
  );

  display.display();
}

// =====================================================
// AULA 3
// PREVIEW DA PRÓXIMA PEÇA
// =====================================================

void desenharPreview(
  uint8_t tipo,
  int startX,
  int startY
) {

  const int tamanho = 2;

  for (int y = 0; y < 4; y++) {

    for (int x = 0; x < 4; x++) {

      if (
        PECAS[tipo][y][x]
      ) {

        display.fillRect(
          startX + x * tamanho,
          startY + y * tamanho,
          tamanho,
          tamanho,
          SSD1306_WHITE
        );
      }
    }
  }
}

// =====================================================
// GAME OVER
// =====================================================

void desenharGameOver() {

  display.clearDisplay();

  display.setTextColor(
    SSD1306_WHITE
  );

  display.setTextSize(2);

  display.setCursor(10, 2);

  display.println("GAME OVER");

  display.setTextSize(1);

  display.setCursor(20, 27);

  display.print("Score: ");

  display.println(score);

  display.setCursor(20, 38);

  display.print("Linhas: ");

  display.println(linhasTotais);

  display.setCursor(8, 54);

  display.print(
    "Botao = reiniciar"
  );

  display.display();
}

// =====================================================
// BORDA DO GRID
// =====================================================

void desenharBorda() {

  display.drawRect(
    0,
    1,
    32,
    62,
    SSD1306_WHITE
  );
}

// =====================================================
// DESENHAR GRID
// =====================================================

void desenharGrid() {

  for (
    int y = 0;
    y < GRID_ROWS;
    y++
  ) {

    for (
      int x = 0;
      x < GRID_COLS;
      x++
    ) {

      if (grid[y][x]) {

        desenharBloco(
          x,
          y
        );
      }
    }
  }
}

// =====================================================
// DESENHAR PEÇA ATUAL
// =====================================================

void desenharPecaAtual() {

  for (int y = 0; y < 4; y++) {

    for (int x = 0; x < 4; x++) {

      if (
        !pecaAtual.forma[y][x]
      ) {

        continue;
      }

      int gridX =
        pecaAtual.x + x;

      int gridY =
        pecaAtual.y + y;

      if (
        gridX >= 0 &&
        gridX < GRID_COLS &&
        gridY >= 0 &&
        gridY < GRID_ROWS
      ) {

        desenharBloco(
          gridX,
          gridY
        );
      }
    }
  }
}

// =====================================================
// DESENHAR BLOCO
// =====================================================

void desenharBloco(
  int gridX,
  int gridY
) {

  int pixelX =
    GRID_X +
    gridX * CELL_SIZE;

  int pixelY =
    GRID_Y +
    gridY * CELL_SIZE;

  display.fillRect(
    pixelX,
    pixelY,
    CELL_SIZE - 1,
    CELL_SIZE - 1,
    SSD1306_WHITE
  );
}
