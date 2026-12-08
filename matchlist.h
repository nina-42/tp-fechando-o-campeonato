#ifndef MATCHLIST_H
#define MATCHLIST_H
#include "match.h"

typedef struct matchlist MatchList;
typedef struct matchnode MatchNode;

MatchList *ml_create(void);
// Em caso de falha (0), a partida continua pertencendo ao chamador.
int ml_append(MatchList *list, Match *match);
int ml_size(const MatchList *list);
// Percurso na ordem do CSV. O chamador apenas consulta os nós e partidas.
const MatchNode *ml_first(const MatchList *list);
const MatchNode *mn_next(const MatchNode *node);
const Match *mn_match(const MatchNode *node);
void ml_free(MatchList *list);

#endif
