# Matriz de rastreabilidade — testes (correção pós-feedback)

**Projeto:** Tetris ESP32 / Wokwi — Grupo Tetris Uniceplac
**Versão do firmware:** AULA 1+2+3 (Wokwi `472646115981907969`)
**Atualização:** 02/12/2026

## Critérios gerais

| ID | Critério | Como medir |
|---|---|---|
| C-EST | Estabilidade (RNF03) | Uma partida completa do start ao game over **sem travar** o loop; Serial continua emitindo eventos |
| C-DEB | Debounce (RNF01) | Um toque curto gera **um** evento no Serial (`ESQUERDA`/`DIREITA`/`GIRAR`/`DESCER`) |
| C-NB | Não bloqueio (RNF02) | Com soft drop ou queda automática, botões laterais ainda respondem na mesma partida |
| C-MEM | Memória (RNF05) | Código usa apenas `grid[20][10]` estático e `PECAS` const — sem `malloc`/`new` |
| C-UX | Usabilidade (RNF06) | Quatro botões rotulados no circuito + setas do teclado no Wokwi acionam as mesmas ações |

> **RNF04 (reescrito):** “Em `JOGANDO`, cada iteração de `loop()` chama `renderizarJogo()`, que limpa o buffer, redesenha e chama `display.display()`.”
> É **decisão de implementação** documentada; o requisito mensurável associado é **C-EST** + atualização visual contínua no OLED.

## Requisitos funcionais

| RF | Caso de teste | Procedimento | Evidência esperada | Resultado | Data |
|---|---|---|---|---|---|
| RF01 | Tela inicial e start | Iniciar simulação; aguardar partida | OLED com TETRIS/UNICEPLAC; Serial: `FSM: TELA_INICIAL -> JOGANDO` | Observado em Wokwi (08_01) | 02/12/2026 |
| RF02 | Sete peças + NEXT | Observar partida e painel NEXT | Peça inicial/NEXT e fixação observadas; sete tipos não foram percorridos | Parcial | 02/12/2026 |
| RF03 | Move E/D | Pressionar ← e → com espaço livre e na parede | Serial `ESQUERDA`/`DIREITA`; peça não atravessa parede | Aprovado* | 31/08 |
| RF04 | Rotação | Girar T quatro vezes; tentar girar O | T volta à forma; O não altera | Aprovado* | 31/08 |
| RF05 | Queda + soft drop | Observar queda; segurar ↓ | Queda periódica; soft drop ~80 ms | Aprovado* | 31/08 |
| RF06 | Colisões | Executar host C++ e observar movimento no Wokwi | Teste do firmware cobre paredes, nascimento e chão; captura Wokwi mostra jogo rodando | Parcial (host com stubs) | 02/12/2026 |
| RF07 | Fixação | Executar cenário de fixação do host C++ | Firmware fixa a peça no grid no teste | Aprovado no host com stubs | 02/12/2026 |
| RF08 | Linhas | Completar linha no cenário controlado do host C++ e executar cenário isolado no Wokwi | Host verifica remoção, deslocamento e pontuação; captura Wokwi registra remoção de linha preparada e 100 pontos | Aprovado no host; cenário controlado observado no Wokwi, sem representar partida longa | 02/12/2026 |
| RF09 | Score/linhas/nível | Completar linhas | Painel S/L/N; Serial Score/Linhas/Nivel | Aprovado* | 14/09 |
| RF10 | Game over + reinício | Aguardar fim natural e acionar reinício | OLED/Serial de game over; transição `GAME_OVER -> JOGANDO` | Observado em Wokwi (08_02/08_04) | 02/12/2026 |

Resultados de 31/08 e 14/09 são registros históricos do Trello/homologação. Os resultados atuais estão discriminados por ambiente e limite acima; a reexecução Wokwi não cobre todos os requisitos.

## Pontuação (declaração)

Firmware usa tabela **100 / 300 / 500 / 800** para 1–4 linhas **sem multiplicar pelo nível** (simplificação em relação ao sistema clássico da Tetris Wiki, que multiplica pelo level).

## Aleatoriedade (declaração)

`randomSeed(micros())` é chamado em `setup()`. No Wokwi, a semente tende a se repetir entre cold starts da simulação; por isso capturas podem mostrar a mesma primeira peça (ex.: Z). Limitação do simulador, não do algoritmo de sorteio em si.

## Testes automatizados

### Espelho conceitual em Python

```bash
python3 tests/test_grid_logic.py
```

Resultado atual: 6/6. Este conjunto verifica um modelo em Python, não o firmware C++. Saída registrada em `docs/evidencias/test_grid_logic.txt`.

### Firmware C++ no host

```bash
tests/run_firmware_host_tests.sh
```

Resultado atual: 7/7. O runner compila o `sketch.ino` real com `g++` e stubs de Arduino/Wire/display. Testa transição de início, colisões, debounce de 50 ms, movimento, fixação/remoção de linha/pontuação, limite de velocidade e game over. É uma execução host com mocks, não uma compilação para ESP32 nem teste físico. Saída: `docs/evidencias/firmware_host_tests.txt`.

| Caso | Mapeamento | Resultado esperado |
|---|---|---|
| `test_spawn_ok` | RF02/RF06 | OK |
| `test_wall_collision` | RF06 | OK |
| `test_floor_and_fix` | RF06/RF07 | OK |
| `test_clear_single_line` | RF08 | OK |
| `test_game_over_spawn` | RF10 | OK |
| `test_score_table_simplified` | RF09 | OK |

## Regressão pós-ajustes

| Período | Responsáveis | Escopo | Resultado |
|---|---|---|---|
| 21/09/2026 – 03/10/2026 | José Ricardo; Allanys | Reexecução no Wokwi após comentários/ajustes no código (sem mudança de funcionalidade) | Sem regressão funcional observada (qualitativo) |

## Evidências a anexar (checklist)

- [ ] Print OLED + Serial no start (RF01) — zoom no texto do Serial
- [ ] Print partida com NEXT e S/L/N (RF02/RF09)
- [ ] Print card Trello com labels **Firmware/Testes** e checklist visível
- [x] Saída do `python3 tests/test_grid_logic.py` — 6/6 (espelho Python)
- [x] Saída de `tests/run_firmware_host_tests.sh` — 7/7 (firmware C++ no host com stubs)
- [ ] Compilação para ESP32 e teste físico em placa
- [ ] Captura Wokwi da remoção de linha e partida longa com procedimento de regressão
- [x] Link do repositório Git neste README
