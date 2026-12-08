#include "teamlist.h"
#include <stdlib.h>

struct node {
    Team *team;
    struct node *prev;
    struct node *next;
};

struct teamlist {
    struct node *first;
    struct node *last;
    int size;
};

TeamList *tl_create(void) {
    TeamList *list = malloc(sizeof(TeamList));
    if (list != NULL) {
        list->first = NULL;
        list->last = NULL;
        list->size = 0;
    }
    return list;
}

int tl_append(TeamList *list, Team *team) {
    struct node *node = malloc(sizeof(struct node));
    if (node == NULL)
        return 0;
    node->team = team;
    node->prev = list->last;
    node->next = NULL;
    if (list->last == NULL)
        list->first = node;
    else
        list->last->next = node;
    list->last = node;
    list->size++;
    return 1;
}

int tl_size(const TeamList *list) {
    return list->size;
}

Team *tl_get(const TeamList *list, int index) {
    if (index < 0 || index >= list->size)
        return NULL;
    struct node *node = list->first;
    for (int i = 0; i < index; i++)
        node = node->next;
    return node->team;
}

Team *tl_find(const TeamList *list, int id) {
    for (struct node *node = list->first; node != NULL; node = node->next) {
        if (team_id(node->team) == id)
            return node->team;
    }
    return NULL;
}

static int comes_before(const Team *a, const Team *b) {
    if (team_points(a) != team_points(b))
        return team_points(a) > team_points(b);
    if (team_wins(a) != team_wins(b))
        return team_wins(a) > team_wins(b);
    if (team_balance(a) != team_balance(b))
        return team_balance(a) > team_balance(b);
    if (team_goals_scored(a) != team_goals_scored(b))
        return team_goals_scored(a) > team_goals_scored(b);
    return team_id(a) < team_id(b);
}

void tl_sort(TeamList *list) {
    // Inserção ordenada: o trecho antes de node já está classificado.
    // Deslocamos os ponteiros para times, mantendo os nós e seus elos.
    for (struct node *node = list->first; node != NULL; node = node->next) {
        Team *team = node->team;
        struct node *position = node;
        while (position->prev != NULL && comes_before(team, position->prev->team)) {
            position->team = position->prev->team;
            position = position->prev;
        }
        position->team = team;
    }
}

void tl_free(TeamList *list) {
    if (list == NULL)
        return;
    struct node *node = list->first;
    while (node != NULL) {
        struct node *next = node->next;
        team_free(node->team);
        free(node);
        node = next;
    }
    free(list);
}
