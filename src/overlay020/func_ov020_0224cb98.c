#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020EffectView;

extern Ov020_02280274 data_ov020_02280274;
extern Ov020_02280764 data_ov020_02280764[];
extern int Ov020_AiCompareBoards(int player);

int func_ov020_0224cb98(Ov020EffectView *effect) {
    u32 i;

    for (i = 0; i < data_ov020_02280274.unk4C8; i++) {
        switch (data_ov020_02280274.unk4D0[i]) {
        case 6:
        case 7:
        case 8:
            if (effect->player == data_ov020_02280764[i].player) {
                return 0;
            }
            break;
        }
    }
    return Ov020_AiCompareBoards(effect->player) < 0;
}
