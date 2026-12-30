typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

extern int Ov020_AiAcceptsFieldDuplicate(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_AiHasEquipTargetWithAtLeast1300Attack(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_AiUsesLevelLimitAreaB(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov020_AiHasEquipTargetWithAtLeast1300Attack(effect, previous) != 0) {
            return 1;
        }
    }
    return 0;
}
