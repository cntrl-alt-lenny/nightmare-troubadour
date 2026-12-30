typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 19;
} UnkSummon;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 pad6[7];
    UnkSummon unk14;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
} Unk_021ca8b8;

extern u32 Card_GetType(int id);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int func_ov020_021d79cc(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveSolemnJudgment(Ov020Effect *effect, Ov020Effect *previous) {
    UnkSummon *summon = &effect->unk14;

    if (effect->effectNegated) {
        return 0;
    }
    if (previous != 0) {
        switch (Card_GetType(previous->id)) {
        case 0x16:
        case 0x17:
            Ov020_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
            previous->activationNegated = 1;
            previous->effectNegated = previous->activationNegated;
            previous->sendToGrave = previous->effectNegated;
            func_ov020_021d79cc(effect, previous->player, previous->slot);
            return 0;
        }
    }
    switch (effect->unk2_6) {
    case 0x1f:
    case 0x20:
    case 0x21:
        if (Ov020_GetSlot(summon->player, summon->slot)->id != 0) {
            Ov020_DisableSlotCopyAndShowNegation(summon->player, summon->slot, summon->copy);
            func_ov020_021d79cc(effect, summon->player, summon->slot);
        }
        break;
    }
    return 0;
}
