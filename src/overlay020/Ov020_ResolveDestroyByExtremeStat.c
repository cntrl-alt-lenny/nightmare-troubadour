typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
    u16 unk6_0 : 3;
    u16 unk6_3 : 13;
    u16 unk8;
} Ov020Effect;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0224e1c8(int player, int id, TargetFilter filter);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int Ov020_GetFittingSlots(Ov020Effect *effect);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern int func_ov020_0222c4dc(void);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveDestroyByExtremeStat(Ov020Effect *effect) {
    int player;
    int slot;
    int best;
    int stat;

    if (effect->unk4_2) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        best = -1;
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot < 5; slot++) {
                if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
                    switch (effect->id) {
                    case 0x1254:
                    case 0x17f2:
                        stat = Ov020_GetSlotAttack(player, slot);
                        if (best < 0 || stat > best) {
                            best = stat;
                        }
                        break;
                    case 0x12e3:
                        stat = Ov020_GetSlotAttack(player, slot);
                        if (best < 0 || stat < best) {
                            best = stat;
                        }
                        break;
                    case 0x1711:
                        stat = func_ov020_021c6fc0(player, slot);
                        if (best < 0 || stat > best) {
                            best = stat;
                        }
                        break;
                    }
                }
            }
        }
        if (best < 0) {
            return 0;
        }
        effect->unk6_0 = 1;
        effect->unk8 = best;
        return 0x7f;
    case 0x7f:
        if (Ov020_CountFittingSlots(effect) > 1) {
            if (effect->id == 0x17f2) {
                func_ov020_021b8a00(effect->player, 0x6d);
            } else {
                func_ov020_021b8a00(effect->player, 0x62);
            }
            if (gOv020_PlayerTypes[effect->player] == 1) {
                func_ov020_0224e1c8(effect->player, effect->id, Ov020_EffectStillFitsSlot);
            } else {
                func_ov020_0222c53c(Ov020_EffectStillFitsSlot);
            }
            return 0x7e;
        }
        Ov020_DestroySlots(effect, Ov020_GetFittingSlots(effect));
        return 0;
    case 0x7e:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7f;
        }
        Ov020_DestroySlot(effect, data_ov020_0228204c.unkA2C,
                data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
        return 0;
    }
    return 0;
}
