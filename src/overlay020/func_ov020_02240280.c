typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 player : 1;
    u32 unk0_1 : 8;
    u32 card : 15;
    u32 unk0_24 : 8;
    u8 pad4[4];
    u8 count;
    u8 pad9[3];
    u16 list[3];
    u16 unk12;
    u8 phase;
} Ov020Summon;

extern Ov020Summon data_ov020_0227f840;
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3a58(int player, int slot);

int func_ov020_02240280(int player, int area, int index) {
    int slot = area + index;
    int i;
    u16 location;

    if (slot > 4) {
        return 0;
    }
    if (player != 1 - data_ov020_0227f840.player) {
        return 0;
    }
    if (Ov020_CanTribute(player, player, slot) == 0) {
        return 0;
    }
    if (data_ov020_0227f840.count == 0) {
        if (Ov020_CountFreeMonsterZones(1 - data_ov020_0227f840.player) == 0) {
            if (func_ov020_021c3a58(player, slot) == 0) {
                return 0;
            }
        }
    } else {
        for (i = 0; i < data_ov020_0227f840.count; i++) {
            location = (u8)player | ((u8)slot << 8);
            if (location == data_ov020_0227f840.list[i]) {
                return 0;
            }
        }
    }
    return 0x800;
}
