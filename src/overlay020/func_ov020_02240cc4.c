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

typedef struct {
    u16 unk0;
    u16 unk2 : 4;
    u16 unk2_4 : 12;
    u16 unk4;
    u16 unk6;
} Ov020Node;

extern Ov020Summon data_ov020_0227f840;
extern Ov020Node data_ov020_022821f4[];
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3a58(int player, int slot);
extern int func_ov020_021bdaa4(int player, int slot);

int func_ov020_02240cc4(int player, int area, int index) {
    int slot = area + index;
    u16 link;
    int requiredCount = 0;

    if (slot > 4) {
        return 0;
    }
    if (Ov020_CanTribute(data_ov020_0227f840.player, player, slot) == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->id != 0x10bc) {
        return 0;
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
    case 0xfde:
        requiredCount = 2;
        break;
    case 0xfdf:
        requiredCount = 4;
        break;
    case 0xfe9:
        requiredCount = 6;
        break;
    }
    link = func_ov020_021ca8b8(player, slot)->unk12;
    while (link != 0) {
        Ov020Node *node = &data_ov020_022821f4[link];
        int type = node->unk2;

        link = node->unk6;
        if (type == 10) {
            int source = node->unk0;
            int sourceSlot = ((u16)source >> 8) & 0xff;
            int sourcePlayer = source & 0xff;

            if (func_ov020_021ca8b8(sourcePlayer, sourceSlot)->id == 0xfee &&
                    func_ov020_021bdaa4(sourcePlayer, sourceSlot) >= requiredCount) {
                return 0x800;
            }
        }
    }
    return 0;
}
