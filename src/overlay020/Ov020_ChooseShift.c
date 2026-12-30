typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    int player;
    int other;
} Ov020Battle;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Ov020Battle gOv020_Battle;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CanActivateRedirectAttackOrEffect(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern int Ov020_AskYesNo(int text);
extern int Ov020_ChooseReplacementEffectTarget(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_0221a18c(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ChooseShift(Ov020Effect *effect, Ov020Effect *previous) {
    int canRedirectEffect;
    int canRedirectAttack;

    switch (data_ov020_02280274.choiceState) {
    case 0:
        canRedirectEffect = Ov020_CanActivateRedirectAttackOrEffect(effect, previous) == 2;
        canRedirectAttack = (effect->event == 0x12 || effect->event == 0x13)
            && gOv020_Battle.player != effect->player
            && gOv020_Battle.other == effect->player
            && Ov020_CountFittingSlots(effect) != 0;
        if (canRedirectEffect && canRedirectAttack) {
            data_ov020_02280274.choiceState = 10;
            return 0;
        }
        if (canRedirectEffect) {
            effect->targets[1] = 1;
        } else {
            effect->targets[1] = 2;
        }
        break;
    case 10:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 2;
        } else {
            Ov020_AskYesNo(0x109);
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 11:
        effect->targets[1] = data_ov020_0228204c.dialogResult + 1;
        data_ov020_02280274.choiceState = 0;
        break;
    }
    switch (effect->targets[1]) {
    case 1:
        return Ov020_ChooseReplacementEffectTarget(effect, previous);
    case 2:
        return func_ov020_0221a18c(effect, previous);
    }
    return 1;
}
