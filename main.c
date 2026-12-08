#include "entrada.h"
#include "relatorio.h"
#include <stdio.h>
#include <stdlib.h>

static const Match *apurar(TeamList *times, const MatchList *partidas) {
    const Match *goleada = NULL;
    for (const MatchNode *no = ml_first(partidas); no != NULL; no = mn_next(no)) {
        const Match *jogo = mn_match(no);
        Team *a = tl_find(times, match_team1(jogo));
        Team *b = tl_find(times, match_team2(jogo));
        int gols_a = match_goals1(jogo);
        int gols_b = match_goals2(jogo);

        // O gol marcado por um time é o gol sofrido pelo adversário.
        team_record(a, gols_a, gols_b);
        team_record(b, gols_b, gols_a);
        if (goleada == NULL || match_margin(jogo) > match_margin(goleada))
            goleada = jogo;
    }
    return goleada;
}

int main(void) {
    TeamList *times = tl_create();
    MatchList *partidas = ml_create();
    int sucesso = 0;

    if (times == NULL || partidas == NULL) {
        fputs("Memória insuficiente para criar as listas.\n", stderr);
    } else if (carregar_times(times) && carregar_partidas(times, partidas)) {
        const Match *goleada = apurar(times, partidas);
        tl_sort(times);
        sucesso = gerar_relatorio(times, ml_size(partidas), goleada);
    }

    ml_free(partidas);
    tl_free(times);
    return sucesso ? EXIT_SUCCESS : EXIT_FAILURE;
}
