#ifndef GAME_OV020_DUEL_TABLES_H
#define GAME_OV020_DUEL_TABLES_H

typedef struct {
    struct {
        int first, second;
    } byPlayer[2];
} Ov020PairedEvents;

#define SUMMON_MATERIAL_COUNT 3

typedef struct {
    int ids[SUMMON_MATERIAL_COUNT];
} Ov020SummonMaterials;

#include "ov020_position.h"

typedef Ov020Point Ov020PilePoint;

typedef struct {
    int v[2];
} Ov020ResultRowPositions;

typedef struct {
    short threshold, factor;
} Ov020DuelBonus;

typedef struct {
    unsigned short group;           /* Values 1 to 4 predict the thresholds. No known reader. */
    unsigned short exp[3];
} Ov020SpiritThresholds;

/* The label at 0x022cc822 falls on levels[0].exp, two bytes into the first record. */
typedef struct {
    char path[28];
    Ov020SpiritThresholds levels[17];
} Ov020PhaseAndLevels;

#endif
