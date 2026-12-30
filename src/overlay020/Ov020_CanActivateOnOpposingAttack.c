typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
} Ov020Effect;

typedef struct {
    int player;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;

int Ov020_CanActivateOnOpposingAttack(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event != 0x12) {
        return 0;
    }
    return gOv020_Battle.player != effect->player;
}
