typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4;
    u16 unk6;
    u16 targets[3];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

extern int gOv020_PlayerTypes[];
extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_AskYesNo(int text);
extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern int Ov020_StartPayLifePoints(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int Ov020_StartDiscardCost(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_StartOfferEffectAndApplyCost(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.startState) {
    case 0:
        if (effect->category == 0) {
            if (Ov020_RunCanActivateTest(effect, previous) == 2) {
                if (gOv020_PlayerTypes[effect->player] == 1) {
                    data_ov020_0228204c.dialogResult = 1;
                } else {
                    Ov020_AskYesNo(0x10e);
                }
                data_ov020_02280274.startState++;
                return 0;
            } else {
                data_ov020_0228204c.dialogResult = 0;
            }
        } else {
            data_ov020_0228204c.dialogResult = 1;
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        effect->targets[2] = data_ov020_0228204c.dialogResult;
        if (data_ov020_0228204c.dialogResult == 0) {
            return 1;
        }
        switch (effect->id) {
        case 0x12f3:
            return Ov020_StartPayLifePoints(effect, previous);
        case 0x14de:
            return Ov020_StartDiscardCost(effect, previous);
        case 0x1624:
            return Ov020_StartMarkOncePerTurn(effect, previous);
        default:
            return 1;
        }
    default:
        return 1;
    }
}
