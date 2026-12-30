typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 unk4_13 : 3;
} Ov020Effect;

extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov020_AiRepliesWithOjamaTrio(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (previous->unk4_13 != 0) {
        return 0;
    }
    return Ov020_CountFreeMonsterZonesFor(effect, 1 - effect->player) == 3;
}
