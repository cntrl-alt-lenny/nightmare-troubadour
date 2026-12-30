#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern Ov020_02280274 data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern int Ov020_RemoveSlotsFromPlay(Ov020Effect *effect, int mask, int flags);
extern void func_ov020_021d4c5c(int player, int handIndex);

int Ov020_StartCardOfSanctity(Ov020Effect *effect) {
    switch (data_ov020_02280274.startState) {
    case 0:
        Ov020_RemoveSlotsFromPlay(effect, ~(1 << (effect->slot + (effect->player << 4))) & (0xffff << (effect->player << 4)), 0);
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (data_ov020_02281058[effect->player & 1].unk0 == 0) {
            data_ov020_02280274.startState++;
            return 0;
        }
        func_ov020_021d4c5c(effect->player, 0);
        return 0;
    }
    return 1;
}
