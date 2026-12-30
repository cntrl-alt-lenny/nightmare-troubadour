#ifndef GAME_CARD_FILES_H_
#define GAME_CARD_FILES_H_

#include "game/types.h"

typedef struct CardRecord {
    u32 id : 13, attack : 9, defence : 9, : 1;
    u32 kind : 4, attribute : 4, level : 4, icon : 3;
    u32 type : 5, rarity : 3, pack : 5, : 4;
} CardRecord;                       /* 8 bytes */

typedef struct {
    int unk00, unk04;
} TextOffsets;
typedef struct {
    u16 unk00, unk02;
} CardLink;
typedef struct CardFiles {
    int unk00;
    char *names;
    union {
        int *words;
        TextOffsets *offsets;
    };
    u16 *sortOrder;
    int *dialogOffsets;
    char *dialog;
    int *gameOffsets;
    char *gameText;
    int *unk20;
    char *unk24;
    char *unk28;
    int *unk2c;
    CardRecord *cards;
    int *unk34;
    u16 *indices;
} CardFiles;                        /* 0x3c bytes */

extern void func_02027cc8(CardFiles *files);
extern CardFiles *func_020198e4(void);

#endif
