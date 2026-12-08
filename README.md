# Fechando o Campeonato

Ana Carolina de Souza e Silva Araújo · Matrícula 20212bsi0014

Este programa em C lê os times de `times.csv` e os placares de `partidas.csv`. Ele mostra a classificação e o resumo do campeonato no terminal e salva a tabela em `classificacao.csv`.

## Como executar

Abra a pasta do projeto no VS Code conectado ao WSL. No terminal do Ubuntu, entre na pasta que contém o `Makefile` e execute:

```sh
make
./campeonato
```

O arquivo `partidas.csv` já vem com os 45 jogos. A pasta `cenarios/` tem as versões vazia, parcial e completa. Para testar o campeonato após 20 jogos, por exemplo:

```sh
cp cenarios/partidas_parcial.csv partidas.csv
./campeonato
```

## Como o código funciona

O `main.c` verifica os resultados. A leitura dos arquivos fica em `entrada.c` e a impressão da tabela e do resumo fica em `relatorio.c`. O projeto usa quatro TADs:

- `Team` guarda o nome, o ID e as estatísticas de cada time. Os pontos e o saldo de gols são calculados quando a tabela é montada.
- `TeamList` guarda os times em uma lista duplamente encadeada. A ordenação por inserção usa o ponteiro para o nó anterior para encontrar a posição de cada time.
- `Match` guarda o ID da partida, os IDs dos dois times e o placar.
- `MatchList` guarda as partidas em uma lista simplesmente encadeada, na ordem do CSV. Assim, se dois jogos tiverem a mesma diferença de gols, o primeiro aparece como a maior goleada.

Na classificação, fica à frente quem tem mais pontos. Em caso de empate, os critérios são mais vitórias, maior saldo de gols, mais gols marcados e, por último, menor ID.
