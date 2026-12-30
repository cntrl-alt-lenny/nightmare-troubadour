typedef unsigned char u8;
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
    u8 pad0[0x158];
    Ov020CardWord unk158[80];
    Ov020CardWord unk298[80];
    Ov020CardWord unk3D8[15];
    Ov020CardWord unk414[95];
    Ov020CardWord unk590[(0x7cc - 0x590) / 4];
} UnkPlayer;

typedef struct {
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
} Ov020Battle;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 data_ov020_0227f9c0;
extern Unk_021ca8b8 data_ov020_0227f9d8;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

Ov020CardWord *Ov020_GetCardWord(int player, int area, int index) {
    int slot;

    switch (area) {
    case 12:
        return &data_ov020_0228104c[player & 1].unk3D8[index];
    case 13:
        return &data_ov020_0228104c[player & 1].unk298[index];
    case 14:
        return &data_ov020_0228104c[player & 1].unk414[index];
    case 15:
        return &data_ov020_0228104c[player & 1].unk590[index];
    case 11:
        return &data_ov020_0228104c[player & 1].unk158[index];
    }
    slot = area + index;
    if (slot > 10) {
        if (player == gOv020_Battle.player && area == gOv020_Battle.slot) {
            return &data_ov020_0227f9c0.card;
        }
        return &data_ov020_0227f9d8.card;
    }
    return &func_ov020_021ca8b8(player, slot)->card;
}
