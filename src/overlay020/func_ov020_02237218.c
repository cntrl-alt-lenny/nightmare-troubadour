typedef unsigned char u8;

typedef struct {
    int player;
    int other;
    int pad8[6];
    int otherSlot;
} Ov020Battle;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9B4[0x9e8 - 0x9b4];
    int unk9E8;
} Unk_0228204c;

extern Ov020Battle gOv020_Battle;
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CanTribute(int player, int a, int b);

int func_ov020_02237218(int player, int area, int index) {
    int slot = area + index;

    if (slot <= 4 && Ov020_CanTribute(gOv020_Battle.player, player, slot) != 0) {
        if (player != data_ov020_0228204c.turnPlayer || data_ov020_0228204c.unk9E8 != slot) {
            return 0x800;
        }
    }
    return 0;
}
