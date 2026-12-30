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
    u8 pad9[9];
    u16 unk12_0 : 1;
    u16 unk12_1 : 1;
    u16 unk12_2 : 4;
    u16 unk12_6 : 3;
    u16 unk12_9 : 7;
} Ov020Summon;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020Summon data_ov020_0227f840;
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3a58(int player, int slot);
extern int Card_HasSameName(int first, int second);
extern int func_ov020_021bcfa0(int player, int slot, int sourceId);

int func_ov020_02240ae4(int player, int area, int index) {
    int slot = area + index;

    if (slot > 4) {
        return 0;
    }
    if (Ov020_CanTribute(data_ov020_0227f840.player, player, slot) == 0) {
        return 0;
    }
    if (data_ov020_0227f840.player != player) {
        if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
            return 0;
        }
    }
    if (Ov020_CountFreeMonsterZones(data_ov020_0227f840.player) == 0) {
        if (data_ov020_0227f840.player != player) {
            return 0;
        }
        if (func_ov020_021c3a58(player, slot) == 0) {
            return 0;
        }
    }
    switch (data_ov020_0227f840.card) {
    case 0x112e:
        if (Card_HasSameName(func_ov020_021ca8b8(player, slot)->id, 0x112d) &&
                func_ov020_021bcfa0(player, slot, 0x1238)) {
            return 0x800;
        }
        break;
    case 0x128c:
        if (Card_HasSameName(func_ov020_021ca8b8(player, slot)->id, 0xff8) &&
                func_ov020_021bcfa0(player, slot, 0x1238)) {
            return 0x800;
        }
        break;
    }
    return 0;
}
