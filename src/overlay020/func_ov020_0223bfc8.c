#include "game/ov020_shared.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;
extern Ov020_02282a4c data_ov020_02282a4c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_0223bfc8(int player, int area, int index) {
    if (player == data_ov020_0228204c.unka50) {
        int slot = area + index;

        if (slot <= 10) {
            if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
                return 0;
            }
            return data_ov020_02282a4c.unk5e == (u16)((u8)player | ((u8)slot << 8)) ? 0 : 0x800;
        }
    }
    return 0;
}
