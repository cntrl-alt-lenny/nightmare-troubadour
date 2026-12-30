typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 8;
    u32 unk0_9 : 15;
    u32 unk0_24 : 8;
    u32 pad4;
    u8 unk8;
} Ov020Summon;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x598];
    u32 unk598;
    u8 pad59C[0x5a4 - 0x59c];
    int unk5A4[1];
} UnkState;

extern Ov020Summon data_ov020_0227f840;
extern UnkState data_ov020_02280274;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c2c04(int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3a58(int player, int slot);

int func_ov020_0223e864(int player, int area, int index) {
    int cardId;
    u32 i;
    int slot = area + index;

    if (slot > 10) {
        return 0;
    }
    if (player != data_ov020_0227f840.unk0_0) {
        return 0;
    }
    cardId = func_ov020_021ca8b8(player, slot)->unk0;
    if (cardId == 0) {
        return 0;
    }
    if (func_ov020_021c2c04(player, slot) != 0) {
        return 0;
    }
    if (data_ov020_0227f840.unk8 == 0) {
        if (Ov020_CountFreeMonsterZones(data_ov020_0227f840.unk0_0) == 0) {
            if (func_ov020_021c3a58(player, slot) == 0) {
                return 0;
            }
        }
    }
    for (i = 0; i < data_ov020_02280274.unk598; i++) {
        if (cardId == data_ov020_02280274.unk5A4[i]) {
            return 0x800;
        }
    }
    return 0;
}
