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

extern void Ov020_QueueGainLifePoints(int side, int amount);
extern void Ov020_QueueLoseLifePointsKindThree(int player, int amount);

int Ov020_ResolveGain3000OrLose5000OrBoth(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->category != 2) {
        Ov020_QueueGainLifePoints(effect->player, 3000);
    } else {
        Ov020_QueueLoseLifePointsKindThree(effect->player, 5000);
    }
    return 0;
}
