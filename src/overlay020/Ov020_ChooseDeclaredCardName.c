typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 13;
    u16 unk4_13 : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    char pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    char pad0[0xa04];
    int unkA04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);

int Ov020_ChooseDeclaredCardName(Ov020Effect *effect) {
    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->choiceCount = effect->unk4_13 = 0;
        func_ov020_021b8a00(effect->player, 0x91);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        switch (effect->id) {
        case 0x1368:
            func_ov020_021b9ef0(effect->player, 0x4a, 0, 0);
            break;
        case 0x1568:
            func_ov020_021b9ef0(effect->player, 0x4c, 0, 0);
            break;
        case 0x169d:
        case 0x16d3:
        case 0x1803:
            func_ov020_021b9ef0(effect->player, 0x4b, 0, 0);
            break;
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
        Ov020_AppendEffectChoice(effect, (u16)data_ov020_0228204c.unkA04);
        func_ov020_021d3e44(effect->player, effect->slot, effect->targets[0]);
        data_ov020_02280274.choiceState++;
        return 0;
    case 3:
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, effect->targets[0]);
        return 1;
    default:
        return 1;
    }
}
