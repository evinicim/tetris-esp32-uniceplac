# Tetris — UNICEPLAC (ESP32 / Wokwi)

Projeto Integrador da disciplina **Projeto Integrado de Engenharia de Produto** (Engenharia de Software, 7º período, UNICEPLAC, 2026/2).

Simulação de um Tetris jogável no **ESP32 DevKit C v4** com display **OLED SSD1306 128×64 (I²C)** e quatro botões, no simulador [Wokwi](https://wokwi.com).

## Equipe

| Integrante | Papel | Frente técnica |
|---|---|---|
| Thiago Simões Felinto | Gerente de Projeto / Scrum Master | Wokwi, Trello, `lerBotoes()` |
| Victor Ramalho Lisboa | Desenvolvedor líder de firmware | Movimentação, temporização, regras, pontuação, Game Over |
| Pedro Lucas Rodrigues Teixeira | Analista de Requisitos / Diagramas | Escopo e diagramas |
| Luis Fellipe Fernandes de Oliveira | Planejamento e Documentação | Display, interface e cronograma |
| José Ricardo do Nascimento Filho | Desenvolvimento / Testes e Integração | Controles e botões |
| Allanys Spindola Silva Costa | Testes e Homologação / QA | Arquitetura e integração |
| Vinícius Mendes Correia | Documentação técnica | Tetrominós, rotação, tabuleiro e colisões |

**Orientador:** Prof. Reinaldo Vieira

## Links

- Repositório GitHub: https://github.com/evinicim/tetris-esp32-uniceplac
- Simulador Wokwi (projeto público): https://wokwi.com/projects/472646115981907969
- Quadro Trello: https://trello.com/b/Vr97FMyw/projeto-integrador-uniceplac-tetris

## Como rodar

### Opção A — Wokwi (recomendado)

1. Abra o link do projeto no Wokwi.
2. Clique em **Start simulation**.
3. Use as setas do teclado ou os botões virtuais:
   - ← esquerda · → direita · ↑ girar · ↓ soft drop
4. Abra o **Serial Monitor** (115200 baud) para ver eventos da FSM e das peças.

### Opção B — a partir deste repositório

1. Crie um projeto ESP32 no Wokwi e copie `sketch.ino`, `diagram.json` e `libraries.txt`.
2. Ou abra no [Wokwi CLI](https://docs.wokwi.com/wokwi-ci/cli-usage) (se instalado):

```bash
wokwi-cli .
```

## Hardware simulado (`diagram.json`)

| Componente | Ligação |
|---|---|
| OLED SSD1306 | SDA→GPIO21, SCL→GPIO22, VCC→3V3, GND→GND |
| Botão ESQUERDA | GPIO32 / GND |
| Botão DIREITA | GPIO33 / GND |
| Botão GIRAR | GPIO25 / GND |
| Botão DESCER | GPIO26 / GND |

> **Nota (correção documental):** o `diagram.json` entregue **não** inclui buzzer. Efeitos sonoros ficaram como Should/Could **não implementados**. Textos e BOM foram alinhados a este circuito.

## Firmware (visão geral)

- Máquina de estados: `TELA_INICIAL` → `JOGANDO` → `GAME_OVER`
- Tabuleiro `uint8_t grid[20][10]`
- Debounce 50 ms; queda com `millis()` (700 ms → mín. 150 ms; soft drop 80 ms)
- Pontuação simplificada: 100 / 300 / 500 / 800 por 1–4 linhas (**sem** multiplicar pelo nível — ver docs)
- Sem `delay()` no laço da partida

## Testes

```bash
python3 tests/test_grid_logic.py
bash tests/run_firmware_host_tests.sh
```

Resultados registrados em `docs/evidencias/`. A suíte C++ compila o `sketch.ino` real no computador com stubs de Arduino/Wire/OLED; ela não substitui compilação para ESP32 nem teste em hardware físico. A matriz de rastreabilidade RF/RNF → caso → evidência está em `docs/matriz_testes.md`.

## Escopo MoSCoW (versão apresentada)

- **Must:** 7 tetrominós, controles, linhas, pontuação, game over — implementados
- **Should:** próxima peça e velocidade progressiva — implementados; som no game over — **não**
- **Could:** som em linha/encaixe e high score EEPROM — **não**
- **Won't:** hardware físico, multijogador, Wi-Fi/Bluetooth

## Estrutura

```
sketch.ino       # firmware
diagram.json     # circuito Wokwi
libraries.txt    # Adafruit GFX + SSD1306
README.md
docs/            # documentação corrigida (MEPE, matriz de testes)
tests/           # testes da lógica do tabuleiro
```

## Licença

Uso acadêmico — UNICEPLAC, Projeto Integrador 2026.
