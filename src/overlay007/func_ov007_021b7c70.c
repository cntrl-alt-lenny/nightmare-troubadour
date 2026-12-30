#include "game/memory_clear.h"
#include <nnsys/fnd_heap.h>
#include "game/shared_scene.h"
#include "game/main_shared.h"
#include "game/ov007_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void func_02007564(void *block, int group);
extern u32 Card_GetId(int index);
extern int Card_IsToken(int id);
extern int func_020274c8(int cardId);

int func_ov007_021b7c70(Ov007_021b8ecc *game) {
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
    game->unk20 = (u16)gSharedState.frame;
    block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 0x1130, 4);
    if (block) {
        func_02007564(block, 0);
    }
    game->unk24 = block;
    game->unk28 = 0;

    for (i = 0; i < 0x433; i++) {
        card = Card_GetId(i + 1);
        if (!Card_IsToken(card) && card != 4998 && card != 4999 &&
            card != 5000 && func_020274c8(card)) {
            int index = game->unk28;
            count = &game->unk28;
            (*count)++;
            game->unk24[index] = card;
        }
    }
    return 1;
}
