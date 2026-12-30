#include "game/ov020_shared.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020_0227f858 data_ov020_0227f858;
extern Unk_021ca8b8 data_ov020_02281084[5];
extern Unk_021ca8b8 data_ov020_02281850[5];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_CopyDuelBytes(void *destination, const void *source, u32 size);

void func_ov020_02249314(Unk_021ca8b8 (*backup)[5], int player) {
    int i;

    for (i = 0; i < 5; i++) {
        data_ov020_0227f858.unk24[i] = (func_ov020_021ca8b8(player, i)->unk14 >> 21) & 1;
    }
    Ov020_CopyDuelBytes(data_ov020_02281084, backup[0], sizeof(backup[0]));
    Ov020_CopyDuelBytes(data_ov020_02281850, backup[1], sizeof(backup[1]));
}
