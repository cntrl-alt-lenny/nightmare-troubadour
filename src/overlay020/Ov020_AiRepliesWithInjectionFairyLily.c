typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

int Ov020_AiRepliesWithInjectionFairyLily(void) {
    if (gOv020_Battle.player == gOv020_Battle.other) {
        return 0;
    }
    if (Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->unk8 != 0) {
        return 0;
    }
    return Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->unk8 == 0;
}
