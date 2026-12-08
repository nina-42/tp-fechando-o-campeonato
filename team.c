#include "team.h"
#include <stdlib.h>
#include <string.h>

struct team {
    int id;
    char *name;
    int wins;
    int draws;
    int losses;
    long long goals_scored;
    long long goals_conceded;
};

Team *team_create(int id, const char *name) {
    Team *t = malloc(sizeof(Team));
    if (t == NULL)
        return NULL;
    // O buffer usado para ler a linha será reutilizado no próximo time.
    t->name = malloc(strlen(name) + 1);
    if (t->name == NULL) {
        free(t);
        return NULL;
    }
    strcpy(t->name, name);
    t->id = id;
    t->wins = 0;
    t->draws = 0;
    t->losses = 0;
    t->goals_scored = 0;
    t->goals_conceded = 0;
    return t;
}

void team_record(Team *t, int scored, int conceded) {
    t->goals_scored += scored;
    t->goals_conceded += conceded;
    if (scored > conceded)
        t->wins++;
    else if (scored == conceded)
        t->draws++;
    else
        t->losses++;
}

int team_id(const Team *t) {
    return t->id;
}

const char *team_name(const Team *t) {
    return t->name;
}

int team_wins(const Team *t) {
    return t->wins;
}

int team_draws(const Team *t) {
    return t->draws;
}

int team_losses(const Team *t) {
    return t->losses;
}

long long team_goals_scored(const Team *t) {
    return t->goals_scored;
}

long long team_goals_conceded(const Team *t) {
    return t->goals_conceded;
}

long long team_balance(const Team *t) {
    return t->goals_scored - t->goals_conceded;
}

int team_points(const Team *t) {
    return 3 * t->wins + t->draws;
}

void team_free(Team *t) {
    if (t != NULL) {
        free(t->name);
        free(t);
    }
}
