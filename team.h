#ifndef TEAM_H
#define TEAM_H

typedef struct team Team;

// O time guarda uma cópia do nome. Quem cria o time deve liberá-lo ou
// transferir essa responsabilidade à lista de times.
Team *team_create(int id, const char *name);
void team_free(Team *t);
void team_record(Team *t, int scored, int conceded);

int team_id(const Team *t);
const char *team_name(const Team *t);
int team_wins(const Team *t);
int team_draws(const Team *t);
int team_losses(const Team *t);
long long team_goals_scored(const Team *t);
long long team_goals_conceded(const Team *t);
long long team_balance(const Team *t);
int team_points(const Team *t);

#endif
