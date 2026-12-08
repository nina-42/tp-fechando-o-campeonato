#include "relatorio.h"
#include <stdio.h>

// %-15s pads to 15 bytes, not 15 visual columns: a name with an accent (e.g., "ESCorpiões")
// uses 2 bytes for "õ", so it comes out one column short. Returns how many UTF-8
// continuation bytes (always 10xxxxxx) s has, i.e., how many extra columns to pad.
static int utf8_continuation_bytes(const char *s) {
    int n = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++)
        if ((*p & 0xC0) == 0x80)
            n++;
    return n;
}

static int escrever_tabela(const TeamList *times) {
    FILE *csv = fopen("classificacao.csv", "w");
    if (csv == NULL) {
        perror("classificacao.csv");
        return 0;
    }
    fprintf(csv, "Pos,ID,Time,V,E,D,GM,GS,S,PG\n");
    printf("%3s %3s %-15s %3s %3s %3s %4s %4s %4s %3s\n",
           "Pos", "ID", "Time", "V", "E", "D", "GM", "GS", "S", "PG");
    for (int i = 0; i < tl_size(times); i++) {
        const Team *t = tl_get(times, i);
        const char *nome = team_name(t);
        int id = team_id(t);
        int v = team_wins(t), e = team_draws(t), d = team_losses(t);
        long long gm = team_goals_scored(t), gs = team_goals_conceded(t);
        long long saldo = team_balance(t);
        int pg = team_points(t);

        printf("%3d %3d %-15s", i + 1, id, nome);
        for (int j = 0; j < utf8_continuation_bytes(nome); j++)
            putchar(' ');
        printf(" %3d %3d %3d %4lld %4lld %4lld %3d\n", v, e, d, gm, gs, saldo, pg);
        fprintf(csv, "%d,%d,%s,%d,%d,%d,%lld,%lld,%lld,%d\n",
                i + 1, id, nome, v, e, d, gm, gs, saldo, pg);
    }
    int erro = ferror(csv);
    if (fclose(csv) != 0 || erro) {
        fputs("Erro ao gravar classificacao.csv.\n", stderr);
        return 0;
    }
    return 1;
}

int gerar_relatorio(const TeamList *times, int disputadas, const Match *goleada) {
    if (!escrever_tabela(times))
        return 0;

    int n = tl_size(times);
    int total = n * (n - 1) / 2; // Cada par de times joga uma única vez.
    printf("\n===== Resumo do campeonato =====\n");
    printf("Partidas disputadas: %d de %d\n", disputadas, total);
    if (disputadas == 0) {
        puts("Nenhuma partida foi disputada.");
        return 1;
    }

    const Team *lider = tl_get(times, 0);
    const Team *ataque = lider;
    const Team *defesa = lider;
    // Em um empate, o primeiro visitado já é o mais bem classificado.
    for (int i = 1; i < n; i++) {
        const Team *t = tl_get(times, i);
        if (team_goals_scored(t) > team_goals_scored(ataque))
            ataque = t;
        if (team_goals_conceded(t) < team_goals_conceded(defesa))
            defesa = t;
    }
    const char *titulo = disputadas == total ? "Campeão" : "Líder";
    printf("%s: %s (%d pontos)\n", titulo, team_name(lider), team_points(lider));
    printf("Melhor ataque: %s (%lld gols marcados)\n",
           team_name(ataque), team_goals_scored(ataque));
    printf("Melhor defesa: %s (%lld gols sofridos)\n",
           team_name(defesa), team_goals_conceded(defesa));

    const Team *a = tl_find(times, match_team1(goleada));
    const Team *b = tl_find(times, match_team2(goleada));
    printf("Maior goleada: %s %d x %d %s\n", team_name(a),
           match_goals1(goleada), match_goals2(goleada), team_name(b));
    return 1;
}
