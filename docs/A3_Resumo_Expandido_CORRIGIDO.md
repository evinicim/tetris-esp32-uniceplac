# Projeto Integrador Tetris: Tetris no ESP32 simulado no Wokwi

**Autores:** Thiago Simões Felinto; Victor Ramalho Lisboa; Pedro Lucas Rodrigues Teixeira; Luis Fellipe Fernandes de Oliveira; José Ricardo do Nascimento Filho; Allanys Spindola Silva Costa; Vinícius Mendes Correia.
**Orientador:** Prof. Reinaldo Vieira.
**Instituição:** Centro Universitário do Planalto Central Apparecido dos Santos (UNICEPLAC), Engenharia de Software.

## Introdução

O Tetris é um jogo de encaixe em que tetrominós descem por um tabuleiro e o jogador os desloca e gira para completar linhas. Sua implementação reúne entrada digital, lógica de estados, estruturas matriciais, temporização e saída gráfica, temas centrais em sistemas embarcados (LEE; SESHIA, 2017). Este projeto integrador desenvolveu uma versão para ESP32 com display OLED SSD1306 e quatro botões, executada no simulador Wokwi. O objetivo foi entregar uma partida jogável com movimentação, rotação, remoção de linhas, pontuação e game over, conforme o escopo proposto na disciplina (UNICEPLAC, 2026).

O protótipo foi desenvolvido entre agosto e novembro de 2026. As iterações integraram circuito, controles, lógica do tabuleiro e display; após a apresentação de setembro, a equipe ajustou o firmware e repetiu os testes funcionais.

Cada tetrominó ocupa quatro células em uma grade. A equipe verificou os deslocamentos antes de atualizar o tabuleiro, aplicando algoritmos e integração entre software e periféricos.

## Metodologia

O estudo tem natureza aplicada, pois constrói e verifica um protótipo para atender a requisitos definidos; o desenvolvimento foi incremental, com entregas por aula e revisão de resultados (GIL, 2017). A equipe priorizou o escopo com MoSCoW: primeiro os requisitos Must, depois os Should e Could, preservando a partida funcional dentro do prazo (AGILE BUSINESS CONSORTIUM, 2026). O trabalho foi dividido em sete frentes, registradas no cronograma e no Trello. Essa organização permitiu integrar o circuito, implementar o firmware e verificar as entregas a cada etapa.

O circuito usa ESP32 DevKit C v4, OLED SSD1306 de 128 × 64 pixels por I²C (SDA 21, SCL 22) e quatro botões nos GPIOs 32, 33, 25 e 26. Cada botão fecha para GND e utiliza INPUT_PULLUP. O programa em C++ usa Wire, Adafruit_GFX e Adafruit_SSD1306. A leitura aplica debounce de 50 ms e o laço usa millis() para temporizar a queda sem bloquear a partida. A configuração foi conferida com a documentação dos componentes (ADAFRUIT INDUSTRIES, 2026; ESPRESSIF SYSTEMS, 2026).

No Trello, o cartão [“Regras, Pontuação e Game Over”](https://trello.com/c/PQYrcZZI/14-regras-pontua%C3%A7%C3%A3o-e-game-over) está na lista Produção. A etiqueta de categoria é Firmware, enquanto Produção/Concluído indica o status. Seu checklist registra 62 de 62 itens concluídos, incluindo detecção de linhas (9/9), remoção (10/10) e descida dos blocos (10/10) (TRELLO, 2026).

A validação combinou três meios: seis testes de um modelo lógico em Python; sete testes do sketch.ino compilado em C++ no computador com stubs para Arduino, Wire e display; e observação de cenários no Wokwi. A matriz relaciona requisito, condição, procedimento, resultado e ambiente. Os cenários verificam colisão, atualização de estado, resposta aos comandos, pontuação e tela de encerramento. A documentação segue conceitos de teste, execução e relato da ISO/IEC/IEEE 29119-1:2022 (ISO/IEC/IEEE, 2022). Os testes no host não equivalem à compilação para ESP32 nem a ensaios no circuito físico. A simulação foi executada no Wokwi, e o código-fonte, a matriz de testes e a documentação estão disponíveis no repositório GitHub, na branch main (WOKWI, 2026; PROJETO INTEGRADOR TETRIS, 2026).

Os requisitos funcionais RF01–RF10 e não funcionais RNF01–RNF06 foram associados a procedimentos e resultados. Cada teste definiu condição observável, como bloqueio nas bordas e em células ocupadas, evento único após debounce, fixação da peça e atualização da pontuação. A matriz separa resultados do Python, do host C++ e do Wokwi para registrar o alcance de cada ambiente. Os cenários de remoção usam uma grade controlada com uma linha completa e verificam a limpeza da linha e o deslocamento das células superiores; a pontuação é conferida para as quantidades de linhas previstas. Esses resultados foram confirmados no teste C++ do host. Em complemento, um cenário controlado no Wokwi registrou a remoção de uma linha e a pontuação correspondente; essa captura não representa uma partida longa (WOKWI, 2026). A definição de condições e resultados observáveis segue práticas de teste de software (SOMMERVILLE, 2011).

## Resultados e discussão

O jogo organiza o fluxo em três estados — TELA_INICIAL, JOGANDO e GAME_OVER —, com transições acionadas pelos controles e pelas condições da partida. A descrição por estados e transições acompanha a modelagem de sistemas reativos discutida por Harel (1987). O tabuleiro é uma matriz estática de 20 × 10 células e as sete formas são matrizes 4 × 4. A rotação transforma a matriz da peça por transposição e inversão das linhas. O firmware verifica colisões nas bordas e contra blocos fixos antes de cada movimento; quando a peça não pode descer, grava suas células no tabuleiro. Linhas completas são removidas e as superiores descem para ocupar o espaço. O OLED apresenta peça atual, prévia NEXT, pontuação e linhas removidas durante a partida.

Os requisitos obrigatórios de geração das peças, controle, rotação, queda, colisões, fixação, limpeza de linhas, pontuação e encerramento foram implementados no firmware. Entre os itens Should, foram entregues o painel NEXT e o aumento progressivo de velocidade. A tabela de pontos é 100, 300, 500 e 800 para uma a quatro linhas removidas, sem multiplicador por nível. O intervalo começa em 700 ms, reduz 80 ms a cada dez linhas e tem mínimo de 150 ms; o soft drop usa 80 ms. O game over exibe a pontuação final e permite iniciar nova partida por botão.

Os efeitos sonoros previstos para game over (Should) e para encaixe ou limpeza de linha (Could), além do recorde em EEPROM (Could), não foram implementados. O circuito contém apenas ESP32, OLED e quatro botões; não há buzzer. Também ficaram fora do escopo o modo multijogador e a conectividade sem fio. A semente aleatória é iniciada por micros(); em cold starts do Wokwi, a sequência pode se repetir, o que limita a variedade observada nas capturas.

Na reexecução do Wokwi foram observados início, painel NEXT, acionamento DIREITA, game over natural com zero pontos e zero linhas, e reinício. Os testes Python passaram em 6/6 casos; os sete testes C++ no host cobriram transição de estado, colisões, debounce, movimento, fixação, remoção de linha, pontuação, temporização e game over. Um ensaio separado no Wokwi registrou a limpeza controlada de linha, sem equivaler a uma partida prolongada.

A validação ficou restrita ao Wokwi e aos testes no host, pois o grupo não dispõe de uma placa ESP32.

## Considerações finais

O objetivo de integrar controles, regras de jogo, temporização e display em um protótipo jogável foi alcançado na simulação. A organização por requisitos e frentes ajudou a concluir as funções obrigatórias e a identificar os recursos opcionais não implementados.

A continuidade é ampliar os ensaios no Wokwi, com comandos repetidos e partidas prolongadas, e avaliar recursos opcionais como recorde e efeitos sonoros.

**Palavras-chave: ESP32; Tetris; sistemas embarcados.**

## Referências

ADAFRUIT INDUSTRIES. Adafruit GFX Library. GitHub, 2026. Disponível em: https://github.com/adafruit/Adafruit-GFX-Library. Acesso em: 2 dez. 2026.

AGILE BUSINESS CONSORTIUM. What is MoSCoW prioritization? 2026. Disponível em: https://www.agilebusiness.org/resource/what-is-moscow-prioritization/. Acesso em: 2 dez. 2026.

ESPRESSIF SYSTEMS. Arduino ESP32. GitHub, 2026. Disponível em: https://github.com/espressif/arduino-esp32. Acesso em: 2 dez. 2026.

GIL, Antonio Carlos. Como elaborar projetos de pesquisa. 6. ed. São Paulo: Atlas, 2017.

HAREL, David. Statecharts: a visual formalism for complex systems. Science of Computer Programming, v. 8, n. 3, p. 231–274, 1987. DOI: https://doi.org/10.1016/0167-6423(87)90035-9.

INTERNATIONAL ORGANIZATION FOR STANDARDIZATION; INTERNATIONAL ELECTROTECHNICAL COMMISSION; IEEE. Software and systems engineering — Software testing — Part 1: General concepts. ISO/IEC/IEEE 29119-1:2022. Geneva: ISO, 2022. Disponível em: https://www.iso.org/standard/81291.html.

LEE, Edward A.; SESHIA, Sanjit A. Introduction to Embedded Systems: a Cyber-Physical Systems Approach. 2. ed. Cambridge: MIT Press, 2017.

PROJETO INTEGRADOR TETRIS. Tetris ESP32/UNICEPLAC. GitHub, 2026. Disponível em: https://github.com/evinicim/tetris-esp32-uniceplac. Acesso em: 2 dez. 2026.

SOMMERVILLE, Ian. Engenharia de software. 9. ed. São Paulo: Pearson, 2011.

TRELLO. Regras, Pontuação e Game Over [cartão]. 2026. Disponível em: https://trello.com/c/PQYrcZZI/14-regras-pontua%C3%A7%C3%A3o-e-game-over. Acesso em: 2 dez. 2026.

UNICEPLAC. Projeto Integrado de Engenharia de Produto: propostas do Projeto Integrador. Brasília: UNICEPLAC, 2026. Material da disciplina.

WOKWI. Wokwi Documentation. 2026. Disponível em: https://docs.wokwi.com. Acesso em: 2 dez. 2026.
