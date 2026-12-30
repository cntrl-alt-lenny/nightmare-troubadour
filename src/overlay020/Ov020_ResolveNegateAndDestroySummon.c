typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 19;
} Ov020SummonEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 choiceOK : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 trapsProtected : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[5];
    u16 targetBase;
    Ov020SummonEvent summon;
} Ov020Effect;

extern void Ov020_DisableSlotCopyAndShowNegation(int player, int slot, int copy);
extern int func_ov020_021d79cc(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveNegateAndDestroySummon(Ov020Effect *effect) {
    Ov020SummonEvent *summon = &effect->summon;

    if (effect->effectNegated) {
        return 0;
    }
    Ov020_DisableSlotCopyAndShowNegation(summon->player, summon->slot, summon->copy);
    func_ov020_021d79cc(effect, summon->player, summon->slot);
    return 0;
}
