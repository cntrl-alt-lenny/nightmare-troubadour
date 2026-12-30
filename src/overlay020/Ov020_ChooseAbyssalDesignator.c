typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;

extern void func_ov020_02238d44(int player, int low, int high);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void func_ov020_02238d28(int player, int effectId);

int Ov020_ChooseAbyssalDesignator(Ov020Effect *effect) {
    switch (data_ov020_02280274.choiceState) {
    case 0:
        func_ov020_02238d44(effect->player, 1, 0xff);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        Ov020_AppendEffectChoice(effect, data_ov020_02282a4c.replyValues[1]);
        Ov020_RequestCardListChoice(1 - effect->player, 0x171f, data_ov020_02282a4c.replyValues[1]);
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
        func_ov020_02238d28(effect->player, effect->id);
        data_ov020_02280274.choiceState++;
        return 0;
    case 3:
        Ov020_AppendEffectChoice(effect, data_ov020_02282a4c.replyValues[0] + 1);
        Ov020_RequestCardListChoice(1 - effect->player, 0x1357,
                data_ov020_02282a4c.replyValues[0] + 1);
        data_ov020_02280274.choiceState++;
        return 0;
    }
    return 1;
}
