#include <stdio.h>
#include <string.h>
#include "structs.h"
#include "game.h"

// **** TYPE EFFECT ****
double getTypeEffect(struct Type atkType, struct Type defType)
{
    for (int i = 0; i < 19; i++)
    {
        if (strcmp(atkType.effects[i].defName, defType.name) == 0)
            return atkType.effects[i].multiplier;
    }
    return 1.0; // none
}

// ****NEXT ALIVE****
int nextAlivePokemon(struct Player *p)
{
    for (int i = 0; i < 6; i++)
    {
        if (p->Pokemons[i].currentHP > 0)
            return i;
    }
    return -1;
}

// **** APPLY DAMAGE ****
void applyDamage(struct Player *p1, struct Player *p2,
                 int p1MoveIndex, int p2MoveIndex,
                 int p1Action, int p2Action)
{
    struct Player *firstP = NULL, *secondP = NULL; // burada geçici pointer oluşturuyoruz ilk hamle yapacak olan: firstp
    int firstMove = -1, secondMove = -1;

    if (p1Action != 1 && p2Action != 1)
        return;

    // *** SPEED CHECK ***
    if (p1Action == 1 && p2Action == 1)
    {
        if (p1->Pokemons[p1->currentIndex].speed >= p2->Pokemons[p2->currentIndex].speed)
        {
            firstP = p1;
            firstMove = p1MoveIndex;
            secondP = p2;
            secondMove = p2MoveIndex;
        }
        else
        {
            firstP = p2;
            firstMove = p2MoveIndex;
            secondP = p1;
            secondMove = p1MoveIndex;
        }
    }
    else if (p1Action == 1)
    {
        firstP = p1;
        firstMove = p1MoveIndex;
    }
    else
    {
        firstP = p2;
        firstMove = p2MoveIndex;
    }

    // **** FIRST ATTACK ****

    struct Pokemon *atkpok = &firstP->Pokemons[firstP->currentIndex];
    struct Player *defPlayer = (firstP == p1) ? p2 : p1;                    
    struct Pokemon *defpok = &defPlayer->Pokemons[defPlayer->currentIndex]; // defence yapan playerdan defence yapacak pokemona ulaşıyoruz 
    struct Move *move = &atkpok->moves[firstMove];

    printf("\n%s's %s moves first!\n", firstP->name, atkpok->name);
    printf("%s uses %s!\n", atkpok->name, move->name);

    double attack = (move->category == PHYSICAL) ? atkpok->attack : atkpok->specialATK; 
    double defense = (move->category == PHYSICAL) ? defpok->defense : defpok->specialDEF;

    double typeEffectValue1 = getTypeEffect(move->type, defpok->types[0]);
    double typeEffectValue2 = getTypeEffect(move->type, defpok->types[1]);

    double stab = 1.0;
    if (strcmp(move->type.name, atkpok->types[0].name) == 0 || strcmp(move->type.name, atkpok->types[1].name) == 0)
    {
        stab = 1.5;
    }
    double damage = move->power * attack / defense;
    damage *= typeEffectValue1 * typeEffectValue2 * stab;

    printf("It deals %d damage!\n", (int)damage);

    defpok->currentHP -= (int)damage;

    if (defpok->currentHP <= 0)
    {
        defpok->currentHP = 0;

        printf("%s couldn't withstand the attack and fainted!\n", defpok->name);

        int next = nextAlivePokemon(defPlayer);
        if (next != -1)
        {
            defPlayer->currentIndex = next;
            printf("%s sends out %s!\n",
                   defPlayer->name,
                   defPlayer->Pokemons[next].name);
        }
        return;
    }

    // *** SECOND ATTACK ***

    if (p1Action == 1 && p2Action == 1)
    {
        atkpok = &secondP->Pokemons[secondP->currentIndex];
        defPlayer = (secondP == p1) ? p2 : p1;
        defpok = &defPlayer->Pokemons[defPlayer->currentIndex];
        move = &atkpok->moves[secondMove];

        printf("\n%s fights back!\n", atkpok->name);
        printf("%s uses %s!\n", atkpok->name, move->name);

        attack = (move->category == PHYSICAL) ? atkpok->attack : atkpok->specialATK;
        defense = (move->category == PHYSICAL) ? defpok->defense : defpok->specialDEF;

        typeEffectValue1 = getTypeEffect(move->type, defpok->types[0]);
        typeEffectValue2 = getTypeEffect(move->type, defpok->types[1]);

        stab = 1.0;
        if (strcmp(move->type.name, atkpok->types[0].name) == 0 ||
            strcmp(move->type.name, atkpok->types[1].name) == 0)
            stab = 1.5;

        damage = move->power * attack / defense;
        damage *= typeEffectValue1 * typeEffectValue2 * stab;

        printf("It deals %d damage!\n", (int)damage);

        defpok->currentHP -= (int)damage;

        if (defpok->currentHP <= 0)
        {
            defpok->currentHP = 0;

            printf("%s couldn't endure the counterattack and fainted!\n", defpok->name);

            int nextpok = nextAlivePokemon(defPlayer);
            if (nextpok != -1)
            {
                defPlayer->currentIndex = nextpok;
                printf("%s sends out %s!\n",
                       defPlayer->name,
                       defPlayer->Pokemons[nextpok].name);
            }
        }
    }
}

//   **** GAME ROUND ****
void gameRound(struct Player *p1, struct Player *p2)
{
    int p1Action, p2Action;
    int p1Move = -1, p2Move = -1;
    int index;  

    printf("\n%s, select an option: \n1-Attack  2-Change Pokemon: ", p1->name);
    scanf("%d", &p1Action);

    if (p1Action == 1)
    {
        for (int i = 0; i < 4; i++)
            printf("%d- %s (Power: %.0f)\n", i + 1,
                p1->Pokemons[p1->currentIndex].moves[i].name,
                p1->Pokemons[p1->currentIndex].moves[i].power);
        scanf("%d", &p1Move);
        p1Move--;
    }

    else // change pokemonu seçtik while a girdik ve pokemon seçtiricez
    {
        while (1)
        {
            for (int i = 0; i < 6; i++)
            {
                if (p1->Pokemons[i].currentHP > 0)
                {
                    printf("%d- %s [%d/%d]\n",
                           i + 1,
                           p1->Pokemons[i].name,
                           p1->Pokemons[i].currentHP,
                           p1->Pokemons[i].maxHP);
                }
                else
                {
                    printf("%d- %s (FAINTED) [%d/%d]\n",
                           i + 1,
                           p1->Pokemons[i].name,
                           p1->Pokemons[i].currentHP,
                           p1->Pokemons[i].maxHP);
                }
            }

            printf("Choose a Pokemon: ");
            scanf("%d", &index);

            if (index < 1 || index > 6)
            {
                printf("Invalid choice! Please select a valid index.\n\n");
                continue;
            }

            if (p1->Pokemons[index - 1].currentHP <= 0)
            {
                printf("Invalid choice! This Pokemon has fainted.\n\n");
                continue;
            }

            p1->currentIndex = index - 1;
            break;
        }
    }

    printf("\n%s: 1-Attack  2-Change Pokemon: ", p2->name);
    scanf("%d", &p2Action);

    if (p2Action == 1)
    {
        for (int i = 0; i < 4; i++)
            printf("%d- %s (Power: %.0f)\n", i + 1,
                   p2->Pokemons[p2->currentIndex].moves[i].name,
                   p2->Pokemons[p2->currentIndex].moves[i].power);
        scanf("%d", &p2Move);
        p2Move--;
    }
    else
    {
        while (1)
        {
            for (int i = 0; i < 6; i++)
            {
                if (p2->Pokemons[i].currentHP > 0)
                {
                    printf("%d- %s [%d/%d]\n",
                           i + 1,
                           p2->Pokemons[i].name,
                           p2->Pokemons[i].currentHP,
                           p2->Pokemons[i].maxHP);
                }
                else
                {
                    printf("%d- %s (FAINTED) [%d/%d]\n",
                           i + 1,
                           p2->Pokemons[i].name,
                           p2->Pokemons[i].currentHP,
                           p2->Pokemons[i].maxHP);
                }
            }

            printf("Choose a Pokemon: ");
            scanf("%d", &index);

            if (index < 1 || index > 6)
            {
                printf("Invalid choice! Please select a valid index.\n\n");
                continue;
            }

            if (p2->Pokemons[index - 1].currentHP <= 0)
            {
                printf("Invalid choice! This Pokemon has fainted.\n\n");
                continue;
            }

            p2->currentIndex = index - 1;
            break;
        }
    }

    applyDamage(p1, p2, p1Move, p2Move, p1Action, p2Action);

    printf("The dust settles as the round comes to an end...\n");
}
// **** GAME ****
void game(struct Player *p1, struct Player *p2)
{
    int roundCount = 1;

    while (nextAlivePokemon(p1) != -1 &&
           nextAlivePokemon(p2) != -1)
    {
        printf("\n========== ROUND %d ==========\n", roundCount);
        printf("Active Pokemons:\n");

        printf("%s - %s (HP: %d/%d)\n",
               p1->name,
               p1->Pokemons[p1->currentIndex].name,
               p1->Pokemons[p1->currentIndex].currentHP,
               p1->Pokemons[p1->currentIndex].maxHP);

        printf("%s - %s (HP: %d/%d)\n",
               p2->name,
               p2->Pokemons[p2->currentIndex].name,
               p2->Pokemons[p2->currentIndex].currentHP,
               p2->Pokemons[p2->currentIndex].maxHP);

        gameRound(p1, p2);

        printf("\n--- Round %d finished ---\n", roundCount);
        roundCount++;
    }

    printf("\n********************G A M E    O V E R*****************************\n");
    if (nextAlivePokemon(p1) != -1)
        printf("\n%s WINS!\n", p1->name);
    else
        printf("\n%s WINS!\n", p2->name);
}