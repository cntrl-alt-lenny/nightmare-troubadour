typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 unk8;
} Ov020Effect;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);

int Ov020_ResolveSkullLair(Ov020Effect *effect) {
    int j;
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->copyLow
            + func_ov020_021ca8b8(effect->player, effect->slot)->copyHigh * 2) {
        return 0;
    }
    if (effect->unk8 == 0) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            for (i = 0; i < 2; i++) {
                int player = effect->player ^ (i == 0 ? 1 : 0);

                for (j = 0; j <= 4; j++) {
                    if (Ov020_EffectStillFitsSlot(effect, player, j)) {
                        Ov020_DestroySlot(effect, player, j);
                        return 0;
                    }
                }
            }
            return 0;
        }
        func_ov020_021b8a00(effect->player, 0x6d);
        func_ov020_0222c53c(Ov020_EffectStillFitsSlot);
        return 0x7f;
    case 0x7f:
        if (func_ov020_0222c4dc() == 0) {
            return 0x80;
        }
        Ov020_DestroySlot(effect, data_ov020_0228204c.unka2c,
                data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34);
        return 0;
    default:
        return 0;
    }
}
