typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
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
extern Unk_021ca8b8 data_ov020_0227f9c0;
extern Unk_021ca8b8 data_ov020_0227f9d8;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021ca540(int player, int area, int index) {
    int slot;
    Unk_021ca8b8 *saved;

    switch (area) {
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        return 0;
    }
    slot = area + index;
    if (slot > 10) {
        if (player == gOv020_Battle.player && area == gOv020_Battle.slot) {
            saved = &data_ov020_0227f9c0;
        } else {
            saved = &data_ov020_0227f9d8;
        }
        return saved->unk8;
    }
    return func_ov020_021ca8b8(player, slot)->unk8;
}
