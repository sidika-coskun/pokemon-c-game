#ifndef STRUCTS_H
#define STRUCTS_H

/* ---------- Type Effect ---------- */
struct TypeEffect
{
    char atkName[20];
    char defName[20];
    float multiplier;
};

/* ---------- Type ---------- */
struct Type
{
    char name[20];
    struct TypeEffect effects[19];
};

/* ---------- Move Category ---------- */
enum Category
{
    PHYSICAL,
    SPECIAL
};

/* ---------- Move ---------- */
struct Move
{
    char name[30];
    struct Type type;         
    enum Category category;
     float power;
};

/* ---------- Pokemon ---------- */
struct Pokemon
{
    char name[30];
    struct Type types[2];      
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int specialATK;
    int specialDEF;
    int speed;
    struct Move moves[4];
};

/* ---------- Player ---------- */
struct Player
{
    char name[30];
    struct Pokemon Pokemons[6];
    int currentIndex;
};

#endif
