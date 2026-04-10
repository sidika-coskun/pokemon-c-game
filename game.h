#ifndef GAME_H
#define GAME_H

#include "structs.h"

void game(struct Player *p1, struct Player *p2);
void gameRound(struct Player *p1, struct Player *p2);
void applyDamage(struct Player *p1, struct Player *p2,
                 int p1MoveIndex, int p2MoveIndex,
                 int p1Action, int p2Action);

int nextAlivePokemon(struct Player *p);
double getTypeEffect(struct Type atkType, struct Type defType);
#endif