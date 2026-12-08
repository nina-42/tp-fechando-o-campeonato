#include "matchlist.h"
#include <stdlib.h>

struct matchnode {
    Match *match;
    struct matchnode *next;
};

struct matchlist {
    MatchNode *first;
    MatchNode *last;
    int size;
};

MatchList *ml_create(void) {
    MatchList *list = malloc(sizeof(MatchList));
    if (list != NULL) {
        list->first = NULL;
        list->last = NULL;
        list->size = 0;
    }
    return list;
}

int ml_append(MatchList *list, Match *match) {
    MatchNode *node = malloc(sizeof(MatchNode));
    if (node == NULL)
        return 0;
    node->match = match;
    node->next = NULL;
    // Inserir no fim conserva a ordem que decide o empate na maior goleada.
    if (list->last == NULL)
        list->first = node;
    else
        list->last->next = node;
    list->last = node;
    list->size++;
    return 1;
}

int ml_size(const MatchList *list) {
    return list->size;
}

const MatchNode *ml_first(const MatchList *list) {
    return list->first;
}

const MatchNode *mn_next(const MatchNode *node) {
    return node->next;
}

const Match *mn_match(const MatchNode *node) {
    return node->match;
}

void ml_free(MatchList *list) {
    if (list == NULL)
        return;
    MatchNode *node = list->first;
    while (node != NULL) {
        MatchNode *next = node->next;
        match_free(node->match);
        free(node);
        node = next;
    }
    free(list);
}
