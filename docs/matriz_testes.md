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
| RF01 | Tela inicial e start | Iniciar simulação; aguardar 3 s **ou** pressionar botão | OLED com TETRIS/UNICEPLAC; Serial: `FSM: TELA_INICIAL -> JOGANDO` | Aprovado* | 31/08 e regressão 21/09–03/10 |
| RF02 | Sete peças + NEXT | Jogar até fixar ≥7 peças; observar NEXT | Serial `Nova peca: [I/O/T/S/Z/J/L]`; painel NEXT | Aprovado* | 31/08 |
| RF03 | Move E/D | Pressionar ← e → com espaço livre e na parede | Serial `ESQUERDA`/`DIREITA`; peça não atravessa parede | Aprovado* | 31/08 |
| RF04 | Rotação | Girar T quatro vezes; tentar girar O | T volta à forma; O não altera | Aprovado* | 31/08 |
| RF05 | Queda + soft drop | Observar queda; segurar ↓ | Queda periódica; soft drop ~80 ms | Aprovado* | 31/08 |
| RF06 | Colisões | Empurrar contra parede/bloco/chão | Sem sobreposição; `verificarColisao` impede | Aprovado* (unitário Python + Wokwi) | 31/08 |
| RF07 | Fixação | Deixar peça pousar | Serial `Peca fixada.` | Aprovado* | 31/08 |
| RF08 | Linhas | Completar ≥1 linha | Serial `Linha removida:`; blocos descem | Aprovado* | Aula 3 / 14/09 |
| RF09 | Score/linhas/nível | Completar linhas | Painel S/L/N; Serial Score/Linhas/Nivel | Aprovado* | 14/09 |
| RF10 | Game over + reinício | Preencher topo; pressionar botão | Serial `===== GAME OVER =====`; nova partida | Aprovado* | 14/09 |

\* Resultados históricos do Trello/homologação; **reexecutar** e anexar prints legíveis do Serial no Drive (pasta Feedback/Arquivos corrigidos).

## Pontuação (declaração)

Firmware usa tabela **100 / 300 / 500 / 800** para 1–4 linhas **sem multiplicar pelo nível** (simplificação em relação ao sistema clássico da Tetris Wiki, que multiplica pelo level).

## Aleatoriedade (declaração)

`randomSeed(micros())` é chamado em `setup()`. No Wokwi, a semente tende a se repetir entre cold starts da simulação; por isso capturas podem mostrar a mesma primeira peça (ex.: Z). Limitação do simulador, não do algoritmo de sorteio em si.

## Testes automatizados (lógica)

```bash
python3 tests/test_grid_logic.py
```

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
- [ ] Saída do `python3 tests/test_grid_logic.py`  
- [ ] Link do repositório Git neste README  
