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
    u16 choiceOK : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 trapsProtected : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer gOv020_Duel[];

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_FindInGrave(int player, int idx);

int Ov020_CanActivateBattleLossOrStandbyRevival(Ov020Effect *effect, Ov020Effect *context) {
    if (effect->event == 0x16) {
        return gOv020_Duel[effect->player & 1].unk0 > 1000;
    }
    if (effect->event == 2) {
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        return Ov020_FindInGrave(effect->player, effect->copy) >= 0;
    }
    return 0;
}
