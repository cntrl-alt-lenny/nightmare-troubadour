#include "game/ov020_card_word.h"
#include "game/ov020_shared.h"

typedef struct {
    int count;
    char pad4[0x7c8];
} UnkCount;

typedef struct {
    char pad0[0xa04];
    u32 unkA04;
} Unk_0228204c;

extern Ov020_02280274 data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern Unk_0228204c data_ov020_0228204c;

extern void func_ov020_021d5394(int player, int handIndex, int opposing);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *func_ov020_021b9a04(int index);
extern int func_ov020_021d4b3c(Ov020_021d4b3c *effect, int player, Ov020CardWord *card);

int Ov020_ResolveBeckoningLight(Ov020_021d4b3c *effect) {
    int count;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        data_ov020_02280274.targetIndex = data_ov020_02281058[effect->player & 1].count;
        return 0x7f;
    case 0x7f:
        if (data_ov020_02281058[effect->player & 1].count == 0) {
            return 0x7e;
        }
        func_ov020_021d5394(effect->player, 0, 0);
        return 0x7f;
    case 0x7e:
        count = data_ov020_02280274.targetIndex;
        if (count >= 0x20) {
            count = 0x20;
        }
        func_ov020_021b9ef0(effect->player, count + 6, effect->id, 0);
        data_ov020_02280274.targetIndex = 0;
        return 0x7d;
    case 0x7d:
        if (data_ov020_02280274.targetIndex < data_ov020_0228204c.unkA04) {
            func_ov020_021d4b3c(effect, effect->player,
                                func_ov020_021b9a04(data_ov020_02280274.targetIndex + 1));
            data_ov020_02280274.targetIndex++;
            return 0x7d;
        }
        return 0;
    }
    return 0;
}
