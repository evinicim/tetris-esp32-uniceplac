# Projeto Integrador Tetris: Tetris no ESP32 simulado no Wokwi

**Autores:** Thiago Simões Felinto; Victor Ramalho Lisboa; Pedro Lucas Rodrigues Teixeira; Luis Fellipe Fernandes de Oliveira; José Ricardo do Nascimento Filho; Allanys Spindola Silva Costa; Vinícius Mendes Correia.
**Orientador:** Prof. Reinaldo Vieira.
**Instituição:** Centro Universitário do Planalto Central Apparecido dos Santos (UNICEPLAC), Engenharia de Software.

## Introdução
O Tetris é um jogo de encaixe em que tetrominós descem por um tabuleiro e o jogador os desloca e gira para completar linhas. Sua implementação reúne entrada digital, lógica de estados, estruturas matriciais, temporização e saída gráfica, temas centrais em sistemas embarcados (LEE; SESHIA, 2017). Este projeto integrador desenvolveu uma versão para ESP32 com display OLED SSD1306 e quatro botões, executada no simulador Wokwi. O objetivo foi entregar uma partida jogável com movimentação, rotação, remoção de linhas, pontuação e game over, conforme o escopo proposto na disciplina (UNICEPLAC, 2026).

A proposta foi realizada por sete estudantes do 7º período de Engenharia de Software do UNICEPLAC. O grupo iniciou o trabalho em 17 de agosto de 2026 e apresentou o jogo em 14 de setembro. Após a apresentação, foram feitos ajustes, testes e revisão da documentação. Este resumo sintetiza o método, a solução implementada, os resultados verificados e as limitações que ainda precisam ser tratadas.

Cada tetrominó ocupa quatro células em uma grade. A equipe verificou os deslocamentos antes de atualizar o tabuleiro, aplicando algoritmos e integração entre software e periféricos.

## Metodologia
O estudo tem natureza aplicada, pois constrói e verifica um protótipo para atender a requisitos definidos; o desenvolvimento foi incremental, com entregas por aula e revisão de resultados (GIL, 2017). A equipe priorizou o escopo com MoSCoW: primeiro os requisitos Must, depois os Should e, por último, os Could. O Trello organizou o trabalho em Demandas, Desenvolvimento, Teste, Homologação e Produção/Concluído, com responsáveis e checklists (TRELLO, 2026).

O projeto foi organizado em sete frentes, com funções registradas no cronograma e no quadro. A equipe iniciou pelo circuito virtual e pela leitura dos botões; integrou então o tabuleiro, as peças, os controles e a temporização; por fim, acrescentou pontuação, remoção de linhas, game over e reinício. A integração ocorreu no simulador Wokwi, que permitiu observar o display e o Monitor Serial sem placa física (WOKWI, 2026).

O firmware foi escrito em C++ com framework Arduino. O circuito usa ESP32 DevKit C v4, display SSD1306 monocromático de 128 × 64 pixels em I²C e quatro botões ligados aos GPIOs 32, 33, 25 e 26. O display usa SDA no GPIO 21 e SCL no GPIO 22. O sketch utiliza Wire, Adafruit_GFX e Adafruit_SSD1306; os detalhes elétricos foram conferidos com a documentação dos componentes (ADAFRUIT INDUSTRIES, 2026; ESPRESSIF SYSTEMS, 2026).

A validação combinou três meios: seis testes de um modelo lógico em Python; sete testes do próprio sketch.ino compilado em C++ no computador com stubs para Arduino, Wire e display; e observação de cenários no Wokwi. A matriz de testes relaciona requisitos, procedimento, resultado e ambiente. Testes com stubs verificam o firmware em ambiente host, mas não representam compilação para ESP32 ou teste físico; essa distinção segue a necessidade de registrar condições e critérios dos testes (SOMMERVILLE, 2011).

Os requisitos funcionais RF01–RF10 e não funcionais RNF01–RNF06 foram associados a procedimentos e resultados. Cada teste definiu condição observável, como bloqueio de colisão, evento único após debounce e atualização de pontuação. A matriz separa resultados do Python, do host C++ e do Wokwi para não generalizar evidências entre ambientes.

## Resultados e discussão
O jogo organiza o fluxo em três estados: TELA_INICIAL, JOGANDO e GAME_OVER. O tabuleiro é uma matriz estática de 20 × 10 células; as sete formas são matrizes 4 × 4. O firmware verifica colisões antes de cada movimento, fixa as peças quando não podem descer e remove as linhas completas, deslocando os blocos acima. A leitura dos botões usa INPUT_PULLUP e debounce de 50 ms. A queda é controlada por millis(), evitando bloquear o laço principal.

Os requisitos obrigatórios de geração das peças, controle, rotação, queda, colisões, fixação, limpeza de linhas, pontuação e encerramento foram implementados no firmware. Entre os itens Should, foram entregues o painel NEXT e o aumento progressivo de velocidade. A tabela de pontos é 100, 300, 500 e 800 para uma a quatro linhas removidas, sem multiplicador por nível. O intervalo começa em 700 ms, reduz 80 ms a cada dez linhas e tem mínimo de 150 ms; o soft drop usa 80 ms.

Os efeitos sonoros previstos para game over (Should) e para encaixe ou limpeza de linha (Could), além do recorde em EEPROM (Could), não foram implementados. O circuito contém apenas ESP32, OLED e quatro botões; não há buzzer. Também ficaram fora do escopo o hardware físico, o modo multijogador e a conectividade sem fio. A semente aleatória é iniciada por micros(); em cold starts do Wokwi, a sequência pode se repetir, o que limita a variedade observada nas capturas.

Na reexecução registrada no Wokwi, foram observados o início, o painel NEXT, um comando DIREITA, o game over natural com zero pontos e zero linhas e o reinício. Os testes Python passaram em 6/6 casos; os testes C++ do firmware no host passaram em 7/7, cobrindo transição de estado, colisões, debounce, movimento, fixação, remoção de linha, pontuação, temporização e game over. A remoção de linha foi confirmada no teste host, mas não foi demonstrada visualmente no Wokwi.

As evidências atuais não comprovam uma partida prolongada, o exercício repetido de todas as setas, a limpeza visual de linha no simulador ou o comportamento em placa física. Também não há uma captura do Trello que mostre simultaneamente uma etiqueta de categoria e o checklist completo. O repositório GitHub contém o firmware, o diagrama, o README, a matriz de testes e o runner host; seus arquivos e commits permitem rastrear a versão analisada (PROJETO INTEGRADOR TETRIS, 2026).

## Considerações finais
O objetivo de integrar controles, regras de jogo, temporização e display em um protótipo jogável foi alcançado na simulação. A organização por requisitos e frentes ajudou a concluir as funções obrigatórias e a identificar os recursos opcionais não implementados.

A validação ficou mais rastreável com testes do firmware no host e evidências recentes do Wokwi, mas ainda não demonstra todos os cenários de uso. Os próximos passos são capturar a limpeza de linha no simulador, executar uma sessão prolongada, testar cada comando de forma repetida e, se houver acesso, validar o circuito em hardware físico.

**Palavras-chave: ESP32; Tetris; sistemas embarcados.**

## Referências

ADAFRUIT INDUSTRIES. Adafruit GFX Library. GitHub, 2026. Disponível em: https://github.com/adafruit/Adafruit-GFX-Library. Acesso em: 2 dez. 2026.

ESPRESSIF SYSTEMS. Arduino ESP32. GitHub, 2026. Disponível em: https://github.com/espressif/arduino-esp32. Acesso em: 2 dez. 2026.

GIL, Antonio Carlos. Como elaborar projetos de pesquisa. 6. ed. São Paulo: Atlas, 2017.

LEE, Edward A.; SESHIA, Sanjit A. Introduction to Embedded Systems: a Cyber-Physical Systems Approach. 2. ed. Cambridge: MIT Press, 2017.

PROJETO INTEGRADOR TETRIS. Tetris ESP32/UNICEPLAC. GitHub, 2026. Disponível em: https://github.com/evinicim/tetris-esp32-uniceplac. Acesso em: 2 dez. 2026.

SOMMERVILLE, Ian. Engenharia de software. 9. ed. São Paulo: Pearson, 2011.

TRELLO. Trello: gerenciamento de projetos. 2026. Disponível em: https://trello.com. Acesso em: 2 dez. 2026.

UNICEPLAC. Projeto Integrado de Engenharia de Produto: propostas do Projeto Integrador. Brasília: UNICEPLAC, 2026. Material da disciplina.

WOKWI. Wokwi Documentation. 2026. Disponível em: https://docs.wokwi.com. Acesso em: 2 dez. 2026.
