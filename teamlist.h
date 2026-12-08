#ifndef TEAMLIST_H
#define TEAMLIST_H
#include "team.h"

typedef struct teamlist TeamList;

TeamList *tl_create(void);
// Só transfere a posse do time à lista quando a inserção tem sucesso (1).
int tl_append(TeamList *list, Team *team);
int tl_size(const TeamList *list);
Team *tl_get(const TeamList *list, int index);
Team *tl_find(const TeamList *list, int id);
void tl_sort(TeamList *list);
void tl_free(TeamList *list);

#endif
