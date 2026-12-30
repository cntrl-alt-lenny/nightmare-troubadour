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
    u32 pad4;
    u8 count;
    u8 pad9[3];
    u16 list[4];
} Ov020Summon;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020Summon data_ov020_0227f840;

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3a58(int player, int slot);

int func_ov020_022408a4(int player, int area, int index) {
    int slot = area + index;
    int i, otherSlot;

    if (slot > 4) {
        return 0;
    }
    if (Ov020_CanTribute(data_ov020_0227f840.player, player, slot) == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 != data_ov020_0227f840.count + 0x1119) {
        return 0;
    }
    if (player != data_ov020_0227f840.player) {
        if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
            return 0;
        }
    }
    if (Ov020_CountFreeMonsterZones(data_ov020_0227f840.player) == 0) {
        if (player == data_ov020_0227f840.player) {
            if (func_ov020_021c3a58(player, slot) != 0) {
                return 0x800;
            }
        }
        for (i = 0; i < data_ov020_0227f840.count; i++) {
            int location = data_ov020_0227f840.list[i];
            if (data_ov020_0227f840.player == (u8)location) {
                if (func_ov020_021c3a58(location & 0xff, (location >> 8) & 0xff) != 0) {
                    return 0x800;
                }
            }
        }
        for (i = data_ov020_0227f840.count + 1; i < 3; i++) {
            for (otherSlot = 0; otherSlot <= 4; otherSlot++) {
                if (func_ov020_021ca8b8(data_ov020_0227f840.player, otherSlot)->unk0 == i + 0x1119) {
                    if (Ov020_CanTribute(data_ov020_0227f840.player, data_ov020_0227f840.player, otherSlot) != 0) {
                        if (func_ov020_021c3a58(data_ov020_0227f840.player, otherSlot) != 0) {
                            return 0x800;
                        }
                    }
                }
            }
        }
        return 0;
    }
    return 0x800;
}
