#include <stdio.h>
#include <stdlib.h>
#include <string.h>   
#include "structs.h"
#include "initialize.h"
#include "game.h"

// cd "C:\Users\Hatice\Desktop\1.sınıf dönem 1\PROJECT\PROJECT"; gcc.exe -Wall -Werror -Wextra *.c -o project.exe; & .\project.exe


int main()
{
    struct Type *Types = malloc(19 * sizeof(struct Type));
    struct Move *Moves = malloc(486 * sizeof(struct Move));
    struct Pokemon *Pokemons = malloc(1015 * sizeof(struct Pokemon));
    struct Player *p1 = malloc(sizeof(struct Player));
    struct Player *p2 = malloc(sizeof(struct Player));

    if (!Types || !Moves || !Pokemons || !p1 || !p2)
    {
        printf("Could not allocate memory!\n");
        return 1;
    }
    printf("Enter Player 1 name: ");
    fgets(p1->name, sizeof(p1->name), stdin);
    p1->name[strcspn(p1->name, "\n")] = '\0';

    printf("Enter Player 2 name: ");
    fgets(p2->name, sizeof(p2->name), stdin);
    p2->name[strcspn(p2->name, "\n")] = '\0';

    initialize(Types, Moves, Pokemons, p1, p2);
    game(p1, p2);

    free(Types);
    free(Moves);
    free(Pokemons);
    free(p1);
    free(p2);

    return 0;
}

