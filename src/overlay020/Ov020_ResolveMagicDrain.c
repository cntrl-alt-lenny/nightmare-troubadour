typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    char pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern int func_ov020_021f3a44(int player, int count, int excludedCopy, int monstersOnly, int spellsOnly);
extern void func_ov020_02238d8c(int player, int effectId);
extern void Ov020_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);
extern u32 Card_GetType(int id);
extern void func_ov020_021d43d0(int player, int area, int copy);
extern int func_ov020_021d79cc(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveMagicDrain(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (func_ov020_021f3a44(1 - effect->player, 1, 0, 0, 1) == 0) {
            return 0x7e;
        }
        func_ov020_02238d8c(1 - effect->player, effect->id);
        return 0x7f;
    case 0x7f:
        if (data_ov020_02282a4c.unk6c == 0) {
            return 0x7e;
        }
        Ov020_RequestDiscardAsCost(1 - effect->player, 1, 0, 1);
        return 0;
    case 0x7e:
        if (previous != 0 && Card_GetType(previous->id) == 0x16) {
            previous->activationNegated = 1;
            previous->effectNegated = previous->activationNegated;
            previous->sendToGrave = previous->effectNegated;
            func_ov020_021d43d0(previous->player, previous->slot, previous->copy);
            func_ov020_021d79cc(effect, previous->player, previous->slot);
        }
        return 0;
    }
    return 0;
}
