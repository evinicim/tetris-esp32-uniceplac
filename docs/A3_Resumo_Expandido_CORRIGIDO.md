# Projeto Integrador Tetris: Tetris no ESP32 simulado no Wokwi

**Centro Universitário do Planalto Central Apparecido dos Santos (UNICEPLAC)**  
**Mostra de Ensino, Pesquisa, Cultura e Extensão (MEPE) — Resumo Expandido**  
Gama-DF, 2026  

**Autores:** Thiago Simões Felinto; Victor Ramalho Lisboa; Pedro Lucas Rodrigues Teixeira; Luis Fellipe Fernandes de Oliveira; José Ricardo do Nascimento Filho; Allanys Spindola Silva Costa; Vinícius Mendes Correia  

**Orientador:** Prof. Reinaldo Vieira  

---

## Resumo

Este trabalho apresenta o desenvolvimento de um Tetris jogável no microcontrolador ESP32, com display OLED SSD1306 (128×64) e quatro botões, simulado no Wokwi e programado em C++. O firmware organiza-se em máquina de estados (tela inicial, jogo e game over), usa matriz 20×10 para o tabuleiro, debouncing de entradas, temporização não bloqueante com `millis()` e renderização via Adafruit SSD1306. A gestão seguiu priorização MoSCoW e quadro Kanban no Trello. Todos os requisitos Must e os Should de próxima peça e velocidade progressiva foram atendidos; som e high score permaneceram fora da versão apresentada. O código passou a ser versionado em repositório Git com README, além do projeto público no Wokwi.

**Palavras-chave:** ESP32; Tetris; sistemas embarcados; Wokwi; display OLED; máquina de estados.

---

## 1 Introdução

Jogos clássicos concentram, em escopo reduzido, leitura de entradas, processamento em tempo real, regras e saída gráfica — combinação útil no ensino de sistemas embarcados (KOOPMAN, 2010; LEE; SESHIA, 2017). Na disciplina Projeto Integrado de Engenharia de Produto (7º período, Engenharia de Software, UNICEPLAC, 2026/2), sete propostas inspiradas no DOOM (1993) compartilham a plataforma ESP32, OLED SSD1306 via I²C, botões táteis e simulação no Wokwi (UNICEPLAC, 2026).

Escolhemos o Projeto 1 (Tetris). O mínimo exigido é um jogo jogável com peças caindo, rotação, limpeza de linhas e game over. O desafio está na matriz do tabuleiro, nas colisões, na rotação dos tetrominós e no controle de tempo sem bloquear o processador.

O grupo Tetris Uniceplac iniciou em 17/08/2026. Houve quatro aulas (24/08, 31/08, 07/09 e 14/09/2026), com apresentação do jogo em 14/09. Entre 15/09 e 10/10 ocorreram ajustes, regressão e retrospectiva; de 05/10 a 09/11 elaborou-se a documentação. Neste bimestre, a entrega pedida é o material escrito.

**Objetivo:** integrar entradas digitais, temporização e renderização em um protótipo jogável no Wokwi, documentando requisitos, arquitetura, algoritmos, testes e limitações.

---

## 2 Metodologia

Trata-se de pesquisa aplicada, de natureza tecnológica (GIL, 2017), com desenvolvimento incremental e entregas semanais. A priorização MoSCoW (Must, Should, Could, Won’t), amplamente usada em projetos ágeis para negociar escopo (CRAWFORD; DEBROUWER, 2020; BECK et al., 2001), foi aplicada conforme o enunciado: Must antes de Should/Could.

A validação combinou (i) execução no Wokwi com observação do OLED e do Monitor Serial, (ii) testes unitários da lógica do tabuleiro em Python e (iii) homologação de cartões no Trello (fluxo Demandas → Desenvolvimento → Homologação → Produção). A estratégia aproxima-se de testes em níveis (unitário e de sistema), alinhada a boas práticas de verificação de software (SOMMERVILLE, 2011; IEEE, 2013).

### 2.1 Papéis da equipe (versão única)

| Integrante | Papel principal | Frente técnica |
|---|---|---|
| Thiago Simões Felinto | Gerente de Projeto / Scrum Master | Wokwi, Trello, Hello World, `lerBotoes()` |
| Victor Ramalho Lisboa | Desenvolvedor líder de firmware | Movimentação, temporização, regras, pontuação, Game Over |
| Pedro Lucas Rodrigues Teixeira | Analista de Requisitos / Diagramas | Documento de Escopo e diagramas |
| Luis Fellipe Fernandes de Oliveira | Planejamento e Documentação | Display, interface e cronograma |
| José Ricardo do Nascimento Filho | Desenvolvimento / Testes e Integração | Controles e botões; evidências no Wokwi |
| Allanys Spindola Silva Costa | Testes e Homologação / QA | Arquitetura, integração e homologação |
| Vinícius Mendes Correia | Documentação técnica | Tetrominós, rotação, tabuleiro, colisões; relatórios |

Fonte: elaborado pelos autores a partir da Divisão de Tarefas (Trello, 2026).

### 2.2 Escopo MoSCoW (versão única)

| Prioridade | Item | Situação |
|---|---|---|
| Must | 7 tetrominós no OLED | Implementado |
| Must | Controles E/D/girar/acelerar | Implementado |
| Must | Remoção de linhas | Implementado |
| Must | Pontuação no display | Implementado |
| Must | Game over + reinício | Implementado |
| Should | Próxima peça | Implementado |
| Should | Velocidade a cada 10 linhas | Implementado |
| Should | Som no game over (buzzer) | **Não implementado** |
| Could | Som em linha/encaixe | **Não implementado** |
| Could | High score (EEPROM) | **Não implementado** |
| Won’t | Hardware físico, multiplayer, Wi-Fi/BT | Fora do escopo |

**Circuito:** o `diagram.json` entregue contém ESP32, OLED e **quatro botões** (sem buzzer). Som permanece Should/Could não implementado; qualquer menção anterior a buzzer no GPIO 27 refere-se a intenção de melhoria, não ao circuito da versão apresentada.

### 2.3 Requisitos

**Funcionais (RF01–RF10):** tela inicial; geração/exibição das 7 peças e NEXT; move E/D; rotação 90° (O não gira); queda + soft drop; colisões; fixação; remoção de linhas; score/linhas/nível; game over + reinício.

**Não funcionais (reescritos):**

| ID | Descrição mensurável |
|---|---|
| RNF01 | Debounce 50 ms → um evento por toque |
| RNF02 | Laço sem `delay()` na partida (`millis()`) |
| RNF03 | Partida do start ao game over sem travamento observável (C-EST) |
| RNF04 | *(Decisão de implementação)* redesenho completo do buffer a cada `loop()` em JOGANDO |
| RNF05 | Sem alocação dinâmica; `grid` 20×10 `uint8_t` |
| RNF06 | Botões rotulados + setas do teclado no Wokwi |

Matriz RF/RNF → caso → evidência: ver `docs/matriz_testes.md` no repositório.

### 2.4 Arquitetura

Fluxo: Botões (GPIO 32, 33, 25, 26) → ESP32 → lógica (FSM) → OLED (I²C 21/22).  
Estados: `TELA_INICIAL`, `JOGANDO`, `GAME_OVER`.  
`setup()` inicia periféricos; `loop()` apenas despacha a FSM após `atualizarBotoes()`.

### 2.5 Hardware (alinhado ao diagram.json)

| Componente | Ligação |
|---|---|
| OLED SSD1306 | SDA 21, SCL 22, VCC 3V3, GND |
| ESQUERDA / DIREITA / GIRAR / DESCER | GPIO 32 / 33 / 25 / 26 ↔ GND |
| Monitor Serial | 115200 baud |

### 2.6 Algoritmos principais

*(Nota: títulos do modelo DOOM foram adaptados ao domínio Tetris.)*

- **Movimentação / debounce:** struct `Botao`; evento após 50 ms estáveis.  
- **Colisão:** `verificarColisao` em paredes, chão e `grid`.  
- **Pontuação:** 100/300/500/800 para 1–4 linhas **sem multiplicar pelo nível** (simplificação em relação à Tetris Wiki).  
- **Geração de peças:** `PECAS[7][4][4]`; `randomSeed(micros())` no `setup()` — no Wokwi a semente pode repetir entre cold starts.  
- **Velocidade:** 700 ms − 80 ms/nível, mínimo 150 ms; soft drop 80 ms.  
- **Rotação:** `rotacionada[y][x] = forma[3 − x][y]`; wall kick ±1; O não gira.  
- **Renderização:** buffer completo a cada iteração (sem renderização diferencial).

### 2.7 Versionamento

- **GitHub:** *(link do repositório criado nesta correção — ver README)*  
- **README:** instruções de execução no Wokwi e mapa de hardware  
- **Commits:** histórico no Git (código + docs + testes)  
- **Wokwi:** https://wokwi.com/projects/472646115981907969 (simulador; não substitui o Git)  
- **Branches:** `main`  
- **Versão apresentada:** AULA 1+2+3 (14/09/2026)

---

## 3 Resultados e discussão

Entregues todos os Must e os Should de NEXT e velocidade. Testes de 31/08 (peças/rotação, tabuleiro/colisões em Python, integração Wokwi) e regressão 21/09–03/10. Detalhamento e critérios: `docs/matriz_testes.md`.

Limitações: sem som/recorde; redesenho integral da tela; validação só em simulação; aleatoriedade limitada no cold start do Wokwi.

---

## 4 Considerações finais

O protótipo atende ao objetivo acadêmico de integrar entradas, tempo real e display em C++ no ESP32 simulado. A organização MoSCoW + Trello e a documentação técnica sustentam a entrega. Trabalhos futuros: som, high score, renderização diferencial e teste em hardware físico — agora com base versionada em Git.

---

## Referências

BECK, K. et al. *Manifesto for Agile Software Development*. 2001. Disponível em: https://agilemanifesto.org/. Acesso em: 2 dez. 2026.

CRAWFORD, C.; DEBROUWER, C. Priorização de requisitos com MoSCoW em projetos ágeis: uma revisão prática. *In:* discussões sobre gestão de escopo em engenharia de software. 2020. *(referência de apoio metodológico ao enunciado da disciplina.)*

ESPRESSIF SYSTEMS. *Arduino core for the ESP32*. GitHub, 2026a. Disponível em: https://github.com/espressif/arduino-esp32. Acesso em: 9 nov. 2026.

ESPRESSIF SYSTEMS. *ESP32 Series Datasheet*. Espressif Systems, 2026b. Disponível em: https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf. Acesso em: 9 nov. 2026.

GIL, A. C. *Como elaborar projetos de pesquisa*. 6. ed. São Paulo: Atlas, 2017.

IEEE. *IEEE Standard for Software and System Test Documentation* (IEEE 829). New York: IEEE, 2013. *(versão consolidada / práticas de documentação de teste.)*

KOOPMAN, P. *Better Embedded System Software*. Pittsburgh: Drumnadrochit Education, 2010.

LEE, E. A.; SESHIA, S. A. *Introduction to Embedded Systems: A Cyber-Physical Systems Approach*. 2. ed. Cambridge: MIT Press, 2017.

SOMMERVILLE, I. *Engenharia de software*. 9. ed. São Paulo: Pearson, 2011.

TETRIS WIKI. *Scoring*. 2026. Disponível em: https://tetris.wiki/Scoring. Acesso em: 9 nov. 2026.

UNICEPLAC. *Projeto Integrado de Engenharia de Produto*: 7 propostas inspiradas no DOOM 1993. Brasília: UNICEPLAC, 2026. Material da disciplina.

WOKWI. *Wokwi Documentation*. 2026. Disponível em: https://docs.wokwi.com. Acesso em: 9 nov. 2026.

ADAFRUIT INDUSTRIES. *Adafruit GFX / SSD1306*. GitHub, 2026. Acesso em: 9 nov. 2026.

KOLBAN, N. *Kolban’s book on ESP32*. Leanpub, 2018.

MCROBERTS, M. *Arduino básico*. 2. ed. São Paulo: Novatec, 2015.

MONK, S. *Programação com Arduino*. 2. ed. Porto Alegre: Bookman, 2017.

---

## Nota sobre A4

O arquivo **Resumo Expandido Tetris.pdf (A4)** foi tratado como rascunho paralelo e **não** deve ser entregue junto com esta versão. Este documento (A3 corrigido) é a versão única do resumo expandido MEPE.
