# Status das correções — 02/12/2026

## Concluído

- Relatório final do Formulário II.B atualizado: identificação, protocolo sem número atribuído, texto condensado, referências, conteúdo e evidências alinhados ao firmware.
- Resumo expandido refeito no modelo oficial da MEPE, com 1.008 palavras no conteúdo principal, três palavras-chave e referências ABNT. O arquivo editável está na pasta `Projeto_Tetris_Editavel`.
- Cronograma mantido como registro retrospectivo, sem inventar linha de base planejada.
- Repositório contém firmware, diagrama, README, matriz de testes e suítes Python e C++ no host.
- Testes atuais: modelo lógico Python 6/6; firmware C++ no host com stubs 7/7. Logs em `docs/evidencias/`.

## Limites ainda não cobertos por evidência

- Não houve compilação final para ESP32 nem teste em placa física.
- A remoção de linha foi testada no host, sem captura visual dessa cena no Wokwi.
- A reexecução visual observou início, NEXT, um evento DIREITA, game over natural e reinício; não foi uma série de testes prolongada nem a verificação repetida de todos os comandos.
- A captura Trello disponível não mostra claramente, ao mesmo tempo, etiqueta de categoria e checklist.
- O protocolo foi registrado no formulário como não atribuído pela instituição até a data de emissão.

## Links

- [Repositório GitHub](https://github.com/evinicim/tetris-esp32-uniceplac)
- [Projeto Wokwi](https://wokwi.com/projects/472646115981907969)
- [Quadro Trello](https://trello.com/b/Vr97FMyw/projeto-integrador-uniceplac-tetris)
