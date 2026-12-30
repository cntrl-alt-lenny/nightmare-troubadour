#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *unk0;
    int state;
    int unk8;
    int timer;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    u32 unk20;
    int *unk24;
    int unk28;
    char pad2C[0x13C];
} Struct_ov007_021b8ecc;

typedef struct {
    char pad0[0x2c];
    u32 unk2c;
} Struct_02094160;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern Struct_ov007_021b8ecc data_ov007_021b8ecc;
extern Struct_02094160 gSharedState;
extern HeapInfo data_02096f64;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern u32 Card_GetId(int index);
extern int Card_IsToken(int id);
extern void *func_020274c8(const char *path);

int func_ov007_021b7c70(Struct_ov007_021b8ecc *game) {
    int i;
    void *block;
    int *count;
    int card;

    MI_CpuClear32(&data_ov007_021b8ecc, sizeof(data_ov007_021b8ecc));
    game->state = 0;
    game->timer = 0;
    game->unk10 = 0;
    game->unk14 = 0;
    game->unk18 = 0;
    game->unk20 = (u16)gSharedState.unk2c;
    block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 0x1130, 4);
    if (block) {
        func_02007564(block, 0);
    }
    game->unk24 = block;
    game->unk28 = 0;

    for (i = 0; i < 0x433; i++) {
        card = Card_GetId(i + 1);
        if (!Card_IsToken(card) && card != 4998 && card != 4999 &&
            card != 5000 && func_020274c8((const char *)card)) {
            int index = game->unk28;
            count = &game->unk28;
            (*count)++;
            game->unk24[index] = card;
        }
    }
    return 1;
}
