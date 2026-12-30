#include "game/ov020_shared.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020PlayerCount data_ov020_02281058[];
extern Ov020PlayerCount data_ov020_0228105c[];
extern Ov020PlayerCount data_ov020_02281060[];
extern Ov020PlayerCount data_ov020_02281064[];
extern Ov020PlayerCount data_ov020_02281068[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021ca278(int player, int area) {
    switch (area) {
    case 12:
        return data_ov020_02281064[player & 1].count;
    case 13:
        return data_ov020_0228105c[player & 1].count;
    case 14:
        return data_ov020_02281060[player & 1].count;
    case 15:
        return data_ov020_02281068[player & 1].count;
    case 11:
        return data_ov020_02281058[player & 1].count;
    }
    return func_ov020_021ca8b8(player, area)->unk0 != 0;
}
