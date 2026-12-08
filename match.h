#ifndef MATCH_H
#define MATCH_H

typedef struct match Match;

Match *match_create(int id, int team1, int team2, int goals1, int goals2);
int match_id(const Match *m);
int match_team1(const Match *m);
int match_team2(const Match *m);
int match_goals1(const Match *m);
int match_goals2(const Match *m);
int match_margin(const Match *m);
void match_free(Match *m);

#endif
