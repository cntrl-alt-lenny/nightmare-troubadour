typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    char pad0[0xa04];
    int unka04;
} Unk_0228204c;

typedef struct {
    char pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_AskForCoinChoice(int text);
extern void func_ov020_02238c34(int player, int slot, int count, int prediction);
extern int Ov020_ResolveDestroyTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveKryuel(Ov020Effect *effect, Ov020Effect *previous) {
    int target;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            target = Ov020_GetTargetSlot(effect, 0);
            if (Ov020_EffectStillFitsSlot(effect, (u8)target, (u8)((u16)target >> 8))) {
                if (gOv020_PlayerTypes[effect->player] == 1) {
                    data_ov020_0228204c.unka04 = Ov020_Random(2);
                } else {
                    Ov020_AskForCoinChoice(0x38);
                }
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        func_ov020_02238c34(effect->player, effect->slot, 1, data_ov020_0228204c.unka04 == 0);
        return 0x7e;
    case 0x7e:
        if (data_ov020_02282a4c.unk6e == 0) {
            return 0;
        }
        return Ov020_ResolveDestroyTarget(effect, previous);
    }
    return 0;
}
