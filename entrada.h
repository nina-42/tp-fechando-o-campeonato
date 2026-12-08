#ifndef ENTRADA_H
#define ENTRADA_H
#include "teamlist.h"
#include "matchlist.h"

int carregar_times(TeamList *times);
int carregar_partidas(const TeamList *times, MatchList *partidas);

#endif
