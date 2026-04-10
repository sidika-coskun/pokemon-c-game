#include <stdio.h>
#include <string.h>
#include "initialize.h"
#include "structs.h"
#include <stdlib.h>
#include <time.h>
void generateUniqueRandomIndices(int arr[], int size, int max);
int isDuplicate(int arr[], int size, int value);
void initialize(struct Type Types[19], struct Move Moves[486], struct Pokemon Pokemons[1015], struct Player *p1, struct Player *p2)
{
    srand(time(NULL));
    initializeTypes(Types);
    initializeMoves(Moves, Types);
    initializePokemons(Pokemons, Types, Moves);
    initializePlayers(p1, p2, Pokemons);
}

void initializeTypes(struct Type Types[19])
{
    FILE *fptr = fopen("types.txt", "r");
    if (!fptr)
    {
        printf("types.txt does not open!\n");
        return;
    }

    // none olmayanlar
    for (int i = 0; i < 18; i++)
    {
        // attack yapanın typelarını alıyoruz
        fscanf(fptr, "%19s", Types[i].name);
        // defencetype ını alıyoruz ve effectini
        for (int j = 0; j < 18; j++)
        {
            fscanf(fptr, "%19s %f",
                   Types[i].effects[j].defName,
                   &Types[i].effects[j].multiplier);

            strcpy(Types[i].effects[j].atkName, Types[i].name);
        }

        // effect vs None
        strcpy(Types[i].effects[18].atkName, Types[i].name);
        strcpy(Types[i].effects[18].defName, "None");
        Types[i].effects[18].multiplier = 1.0;
    }

    fclose(fptr);

    // None type
    strcpy(Types[18].name, "None");

    for (int j = 0; j < 19; j++)
    {
        strcpy(Types[18].effects[j].atkName, "None");
        strcpy(Types[18].effects[j].defName, Types[j].name);
        Types[18].effects[j].multiplier = 1.0;
    }
}

void initializeMoves(struct Move Moves[486], struct Type Types[19])
{
    FILE *fptr = fopen("moves.txt", "r");
    if (!fptr)
    {
        printf("moves.txt does not open!\n");
        return;
    }

    char typeName[20];
    char categoryStr[20];

    for (int i = 0; i < 486; i++)
    {
        // moves dosyasından veri okuma

        if (fscanf(fptr, "%29s %19s %19s %f",
                   Moves[i].name,
                   typeName,
                   categoryStr,
                   &Moves[i].power) != 4)
        {
            printf("READ ERROR at move %d\n", i);
        }

        for (int j = 0; j < 19; j++)
        {
            if (strcmp(typeName, Types[j].name) == 0)
            {
                Moves[i].type = Types[j];
                break;
            }
        }

        if (strcmp(categoryStr, "Physical") == 0)
            Moves[i].category = PHYSICAL;
        else
            Moves[i].category = SPECIAL;
    }

    fclose(fptr);
}

void initializePokemons(struct Pokemon Pokemons[1015], struct Type Types[19], struct Move Moves[486])
{
    FILE *fptr = fopen("pokemon.txt", "r");
    if (!fptr)
    {
        printf("pokemon.txt does not open!\n");
        return;
    }

    char type1[20], type2[20];

    for (int i = 0; i < 1015; i++)
    {
        fscanf(fptr, "%19s %19s %19s %d %d %d %d %d %d",
               Pokemons[i].name,
               type1,
               type2,
               &Pokemons[i].maxHP,
               &Pokemons[i].attack,
               &Pokemons[i].defense,
               &Pokemons[i].specialATK,
               &Pokemons[i].specialDEF,
               &Pokemons[i].speed);

        Pokemons[i].currentHP = Pokemons[i].maxHP;

        // type1
        for (int j = 0; j < 19; j++)
        {
            if (strcmp(type1, Types[j].name) == 0)
            {
                Pokemons[i].types[0] = Types[j];
                break;
            }
        }

        // type2
        if (strcmp(type2, "-") == 0)
        {
            Pokemons[i].types[1] = Types[18];
        }
        else
        {
            for (int j = 0; j < 19; j++)
            {
                if (strcmp(type2, Types[j].name) == 0)
                {
                    Pokemons[i].types[1] = Types[j];
                    break;
                }
            }
        }
        int indices[4];

        generateUniqueRandomIndices(indices, 4, 486);

        for (int m = 0; m < 4; m++)
        {
            Pokemons[i].moves[m] = Moves[indices[m]];
        }
    }

    fclose(fptr);
}

int isDuplicate(int arr[], int size, int value)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == value)
            return 1;
    }
    return 0;
}
void generateUniqueRandomIndices(int arr[], int size, int max)
{
    int count = 0;

    while (count < size)
    {
        int generatedRandomValue = rand() % max;

        if (!isDuplicate(arr, count, generatedRandomValue))
        {
            arr[count] = generatedRandomValue;
            count++;
        }
    }
}
void initializePlayers(struct Player *p1, struct Player *p2, struct Pokemon Pokemons[1015])
{
    int selectedPokemonIndex1[6];
    int selectedPokemonIndex2[6];
    // fill the player1's pokemon index
    generateUniqueRandomIndices(selectedPokemonIndex1, 6, 1015);
    int count = 0;
    // fill the player2's pokemon index
    while (count < 6)
    {
        int r = rand() % 1015;

        if (!isDuplicate(selectedPokemonIndex2, count, r) && !isDuplicate(selectedPokemonIndex1, 6, r))
        {
            selectedPokemonIndex2[count] = r;
            count++;
        }
    }
    // put the exact places
    for (int i = 0; i < 6; i++)
    {
        p1->Pokemons[i] = Pokemons[selectedPokemonIndex1[i]];
        p2->Pokemons[i] = Pokemons[selectedPokemonIndex2[i]];
    }

    p1->currentIndex = 0;
    p2->currentIndex = 0;
}
