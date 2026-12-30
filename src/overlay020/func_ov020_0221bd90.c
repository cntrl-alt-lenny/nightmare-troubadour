typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern void func_ov020_02238d28(int player, int effectId);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);

int func_ov020_0221bd90(Ov020Effect *effect) {
    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        func_ov020_02238d28(effect->player, effect->id);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        func_ov020_021d3e44(effect->player, effect->slot, data_ov020_02282a4c.unk6c + 1);
        Ov020_AppendEffectChoice(effect, data_ov020_02282a4c.unk6c + 1);
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
        Ov020_RequestCardListChoice(1 - effect->player, 0x1357, data_ov020_02282a4c.unk6c + 1);
        data_ov020_02280274.choiceState++;
        return 0;
    default:
        return 1;
    }
}
