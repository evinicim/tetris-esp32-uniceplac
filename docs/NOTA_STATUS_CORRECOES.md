# Status documental — 02/12/2026

## Versões para entrega

- `Projeto_Tetris_Editavel/Relatório Final.docx`: Formulário II.B identificado como relatório final, com protocolo registrado como não atribuído, evidências de execução e referências revisadas.
- `Projeto_Tetris_Editavel/Relatório Expandido.docx`: resumo no modelo MEPE, com aproximadamente 1.100 palavras no corpo, dentro do limite de 1.000–1.500 do modelo MEPE; palavras-chave após as considerações finais e citações no corpo para Trello, Wokwi, GitHub e Sommerville.
- Cronograma: retrospectivo, sem linha de base inventada; removido “Semana inicial exibida”, papel alinhado a “Gerente de Projeto / Scrum Master” e impressão configurada em A3 paisagem, 80%, com paginação em quatro folhas.

## Evidências e escopo de validação

- Testes do modelo lógico Python: 6/6.
- Testes C++ do firmware no host com stubs: 7/7, incluindo limpeza de linha.
- Wokwi: início, painel NEXT, comando DIREITA, game over natural com 0 pontos e 0 linhas e reinício observados. Foi executado cenário controlado de limpeza de linha no Wokwi com a rotina do firmware; o Monitor Serial registrou linha 19 removida, 100 pontos e 1 linha. O bloco de teste foi temporário e não integra nem foi salvo no firmware de entrega. Evidência: `evidencias e prints/08_firmware_wokwi_reexecutado/08_05_linha_completa_removida_wokwi_20261202.png`.
- Não houve ensaio em placa física porque o grupo não dispõe de ESP32.
- Cartão Trello “Regras, Pontuação e Game Over”: etiqueta de categoria Firmware e etiqueta de status Produção/Concluído; checklist 62/62, com detecção de linhas 9/9, remoção 10/10 e descida dos blocos 10/10. O cartão é citado por link direto no relatório, que diferencia a etiqueta de categoria da etiqueta de status; nenhuma nova captura Trello foi anexada.
- Número de protocolo: não atribuído pela instituição até a emissão do relatório.

## Links

- [Repositório GitHub](https://github.com/evinicim/tetris-esp32-uniceplac)
- [Projeto Wokwi](https://wokwi.com/projects/472646115981907969)
- [Quadro Trello](https://trello.com/b/Vr97FMyw/projeto-integrador-uniceplac-tetris)
- [Cartão Trello — Regras, Pontuação e Game Over](https://trello.com/c/PQYrcZZI/14-regras-pontua%C3%A7%C3%A3o-e-game-over)
