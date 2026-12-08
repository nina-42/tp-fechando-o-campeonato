#include "entrada.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Retorna 1 para uma linha completa, 0 no fim do arquivo e -1 em erro.
// Aceita tanto a quebra de linha do Linux quanto a do Windows.
static int ler_linha(FILE *arquivo, char linha[], int capacidade) {
    if (fgets(linha, capacidade, arquivo) == NULL)
        return ferror(arquivo) ? -1 : 0;
    if (strchr(linha, '\n') == NULL && !feof(arquivo))
        return -1;
    linha[strcspn(linha, "\r\n")] = '\0';
    return 1;
}

// Avança até o próximo campo somente se o número e o separador forem válidos.
static int ler_numero(char **campo, char separador, int *valor) {
    char *fim;
    errno = 0;
    long numero = strtol(*campo, &fim, 10);
    if (fim == *campo || *fim != separador || errno == ERANGE ||
        numero < 0 || numero > INT_MAX)
        return 0;
    *valor = (int)numero;
    *campo = fim;
    if (separador != '\0')
        (*campo)++;
    return 1;
}

static int inserir_time(TeamList *times, char linha[]) {
    int id;
    char *nome = linha;
    if (!ler_numero(&nome, ',', &id) || id > 9 || *nome == '\0' ||
        strchr(nome, ',') != NULL || tl_find(times, id) != NULL)
        return 0;

    Team *time = team_create(id, nome);
    if (time == NULL)
        return 0;
    if (!tl_append(times, time)) {
        team_free(time);
        return 0;
    }
    return 1;
}

int carregar_times(TeamList *times) {
    FILE *arquivo = fopen("times.csv", "r");
    if (arquivo == NULL) {
        perror("times.csv");
        return 0;
    }
    char linha[512];
    int numero_linha = 1;
    int estado = ler_linha(arquivo, linha, sizeof(linha)); // Cabeçalho.
    int ok = estado == 1;
    while (ok && (estado = ler_linha(arquivo, linha, sizeof(linha))) == 1) {
        numero_linha++;
        ok = inserir_time(times, linha);
    }
    fclose(arquivo);
    if (!ok || estado < 0) {
        fprintf(stderr, "Erro ao carregar times.csv, linha %d.\n",
                numero_linha + (estado < 0));
        return 0;
    }
    if (tl_size(times) != 10) {
        fputs("times.csv deve conter os dez clubes, com IDs de 0 a 9.\n", stderr);
        return 0;
    }
    return 1;
}

static int jogo_repetido(const MatchList *partidas, int id, int a, int b) {
    for (const MatchNode *no = ml_first(partidas); no != NULL; no = mn_next(no)) {
        const Match *jogo = mn_match(no);
        int x = match_team1(jogo);
        int y = match_team2(jogo);
        if (match_id(jogo) == id || (a == x && b == y) || (a == y && b == x))
            return 1;
    }
    return 0;
}

static int inserir_partida(const TeamList *times, MatchList *partidas, char linha[]) {
    int id, a, b, gols_a, gols_b;
    char *campo = linha;
    if (!ler_numero(&campo, ',', &id) || !ler_numero(&campo, ',', &a) ||
        !ler_numero(&campo, ',', &b) || !ler_numero(&campo, ',', &gols_a) ||
        !ler_numero(&campo, '\0', &gols_b))
        return 0;
    if (a == b || tl_find(times, a) == NULL || tl_find(times, b) == NULL ||
        jogo_repetido(partidas, id, a, b))
        return 0;

    Match *jogo = match_create(id, a, b, gols_a, gols_b);
    if (jogo == NULL)
        return 0;
    if (!ml_append(partidas, jogo)) {
        match_free(jogo);
        return 0;
    }
    return 1;
}

int carregar_partidas(const TeamList *times, MatchList *partidas) {
    FILE *arquivo = fopen("partidas.csv", "r");
    if (arquivo == NULL) {
        perror("partidas.csv");
        return 0;
    }
    char linha[512];
    int numero_linha = 1;
    int estado = ler_linha(arquivo, linha, sizeof(linha)); // Cabeçalho.
    int ok = estado == 1;
    while (ok && (estado = ler_linha(arquivo, linha, sizeof(linha))) == 1) {
        numero_linha++;
        ok = inserir_partida(times, partidas, linha);
    }
    fclose(arquivo);
    if (!ok || estado < 0) {
        fprintf(stderr, "Erro ao carregar partidas.csv, linha %d.\n",
                numero_linha + (estado < 0));
        return 0;
    }
    return 1;
}
