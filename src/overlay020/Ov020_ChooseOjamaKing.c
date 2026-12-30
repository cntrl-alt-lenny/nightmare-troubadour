typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 unk4_13 : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020Effect;

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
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

extern int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void func_ov020_0222c508(Ov020SlotTest test);
extern void func_ov020_0222c53c(Ov020SlotTest test);
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021d45ec(int player, int area);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern int func_ov020_02219320(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseOjamaKing(Ov020Effect *effect) {
    int player, slot;

    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->unk4_13 = 0;
        effect->choiceCount = effect->unk4_13;
        if (Ov020_CountSlotsWhere(effect, func_ov020_02219320) == 0) {
            return -1;
        }
        func_ov020_021b8a00(effect->player, 0x9b);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, func_ov020_02219320);
        } else {
            func_ov020_0222c508(func_ov020_02219320);
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
    case 4:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, func_ov020_02219320);
        } else {
            func_ov020_0222c53c(func_ov020_02219320);
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (func_ov020_0222c4dc() != 0) {
            player = data_ov020_0228204c.unka2c;
            slot = data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34;
            func_ov020_021d45ec(player, slot);
            Ov020_AppendEffectChoice(effect, (u16)((u8)player | ((u8)slot << 8)));
            if (Ov020_CountSlotsWhere(effect, func_ov020_02219320) == 0) {
                return 1;
            }
            data_ov020_02280274.choiceState++;
            return 0;
        }
        if (effect->choiceCount != 0) {
            return 1;
        }
        data_ov020_02280274.choiceState--;
        return 0;
    }
    return 1;
}
