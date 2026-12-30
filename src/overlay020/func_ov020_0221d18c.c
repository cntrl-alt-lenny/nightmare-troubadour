typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
} UnkState;

typedef struct {
    int player;
    int other;
    u8 pad8[0x14];
    int slot;
    int otherSlot;
} Ov020Battle;

typedef struct {
    u8 pad0[0xa04];
    int unka04;
    u8 pada08[0x24];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

extern UnkState data_ov020_02280274;
extern Ov020Battle gOv020_Battle;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern int Ov020_AiPickEquipTarget(Ov020Effect *effect, int player, int exclude, int allowFallback);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_0221d18c(Ov020Effect *effect) {
    int available;
    int other;
    int slot;
    int player;

    switch (data_ov020_02280274.unk4b0) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        available = Ov020_CountFittingSlots(effect) > 0;
        other = 0;
        if ((u16)(effect->event + 0xffee) <= 1) {
            player = gOv020_Battle.player;
            slot = gOv020_Battle.slot;
            if (func_ov020_021ca8b8(player, slot)->id != 0
                && func_ov020_021ca8b8(player, slot)->unk8 == 0
                && func_ov020_021c0274(player, slot) != 0) {
                if (effect->player != player) {
                    other = 1;
                }
            }
        }
        if (available && other) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0228204c.unka04 = 2;
            } else {
                func_ov020_021b88fc(0x103, 0x1a0, 0x1a1, 0x1a2, 0, 0xf);
            }
        } else if (other) {
            data_ov020_0228204c.unka04 = 0;
        } else if (available) {
            data_ov020_0228204c.unka04 = 1;
        }
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        effect->targets[2] = data_ov020_0228204c.unka04 + 1;
        if (data_ov020_0228204c.unka04 != 1) {
            Ov020_AddTarget(effect, gOv020_Battle.player, gOv020_Battle.slot);
        }
        if (data_ov020_0228204c.unka04 == 0) {
            return 1;
        }
        data_ov020_02280274.unk4b0++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            slot = Ov020_AiPickEquipTarget(effect, effect->player, -1, 1);
            Ov020_AddTarget(effect, effect->player, slot);
            return 1;
        }
        func_ov020_021b8a00(effect->player, 0x79);
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        data_ov020_02280274.unk4b0++;
        return 0;
    case 3:
        if (func_ov020_0222c4dc() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.unka2c,
                    data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34);
            return 1;
        }
        data_ov020_02280274.unk4b0--;
        return 0;
    }
    return 0;
}
