typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
    u16 unk6C;
    u16 unk6E;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern void func_ov020_02238d44(int player, int low, int high);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);

int Ov020_ChooseAttribute(Ov020Effect *effect) {
    int value;

    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        func_ov020_02238d44(effect->player, 1, 0xff);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        value = data_ov020_02282a4c.unk6E;
        func_ov020_021d3e44(effect->player, effect->slot, value);
        Ov020_AppendEffectChoice(effect, value);
        Ov020_RequestCardListChoice(1 - effect->player, 0x171f, value);
        data_ov020_02280274.choiceState++;
        return 0;
    }
    return 1;
}
