typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int direct;
    int padC[5];
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021f7bd8(void) {
    if (gOv020_Battle.direct != 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->unkC != 0) {
        return 0;
    }
    return func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->unk8 != 0;
}
