#ifndef INITIALIZE_H
#define INITIALIZE_H

#include "structs.h"

void initialize(struct Type Types[19], struct Move Moves[486], struct Pokemon Pokemons[1015], struct Player *p1, struct Player *p2);

void initializeTypes(struct Type Types[19]);
void initializeMoves(struct Move Moves[486], struct Type Types[19]);
void initializePokemons(struct Pokemon Pokemons[1015], struct Type Types[19], struct Move Moves[486]);
void initializePlayers(struct Player *p1, struct Player *p2,
                       struct Pokemon Pokemons[1015]);
void generateUniqueRandomIndices(int arr[], int size, int max);
int isDuplicate(int arr[], int size, int value);

#endif
