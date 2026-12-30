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
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 pad9[3];
    u16 unkC[3];
    u16 unk12_0 : 1;
    u16 unk12_1 : 1;
    u16 unk12_2 : 4;
    u16 unk12_6 : 3;
    u16 unk12_9 : 7;
} Ov020Summon;

extern Ov020Summon data_ov020_0227f840;
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int func_ov020_021c3768(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3a58(int player, int slot);

int func_ov020_02240eb8(int player, int area, int index) {
    int slot = area + index;
    int i;
    int count;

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
    count = data_ov020_0227f840.unk8;
    if (count == 0) {
        if (Ov020_CountFreeMonsterZones(data_ov020_0227f840.player) == 0) {
            if (player != data_ov020_0227f840.player || func_ov020_021c3a58(player, slot) == 0) {
                return 0;
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            if ((u16)((u8)player | ((u8)slot << 8)) == data_ov020_0227f840.unkC[i]) {
                return 0;
            }
        }
    }
    return 0x800;
}
