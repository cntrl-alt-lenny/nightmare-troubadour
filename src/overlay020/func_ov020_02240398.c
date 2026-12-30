typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u8 pad4[4];
    u8 count;
    u8 pad9[3];
    u16 list[3];
    u16 unk12_0 : 1;
    u16 unk12_1 : 1;
    u16 unk12_2 : 1;
    u16 unk12_3 : 1;
    u16 unk12_4 : 12;
    u8 phase;
    u8 unk15;
    u8 unk16;
    u8 unk17;
} Ov020Summon;

typedef struct {
    u32 card : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern Ov020Summon data_ov020_0227f840;
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int func_ov020_021c3768(int tributingPlayer, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3a58(int player, int slot);

int func_ov020_02240398(int player, int area, int index) {
    int slot = area + index;
    int i;
    u16 location;

    if (slot > 4) {
        return 0;
    }
    if (data_ov020_0227f840.unk12_1) {
        if (Ov020_CanTribute(data_ov020_0227f840.player, player, slot) == 0) {
            return 0;
        }
    } else {
        if (func_ov020_021c3768(data_ov020_0227f840.player, player, slot) == 0) {
            return 0;
        }
    }
    if (data_ov020_0227f840.count == 0) {
        switch (func_ov020_021ca8b8(player, slot)->card) {
        case 0x13e5:
        case 0x13e7:
            return 0x800;
        default:
            return 0;
        }
    }
    for (i = 0; i < data_ov020_0227f840.count; i++) {
        location = (u8)player | ((u8)slot << 8);
        if (location == data_ov020_0227f840.list[i]) {
            return 0;
        }
    }
    if (Ov020_CountFreeMonsterZones(data_ov020_0227f840.player) == 0) {
        if ((data_ov020_0227f840.list[0] & 0xff) != data_ov020_0227f840.player ||
            func_ov020_021c3a58(data_ov020_0227f840.list[0] & 0xff,
                                (data_ov020_0227f840.list[0] >> 8) & 0xff) == 0) {
            if (player != data_ov020_0227f840.player || func_ov020_021c3a58(player, slot) == 0) {
                return 0;
            }
        }
    }
    return 0x800;
}
