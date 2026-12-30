typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef union {
    u32 raw;
    struct {
        u32 id : 13;
        u32 player : 1;
        u32 unk0_14 : 18;
    } bits;
} UnkCard;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9E8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int func_ov020_021c9e3c(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_02241118(int player, u32 *card, int unk2, int unk3, int unk4);

int func_ov020_022373f4(int player) {
    while (data_ov020_0228204c.unk9E8 < 5) {
        int slot = data_ov020_0228204c.unk9E8 + 5;
        int id = func_ov020_021ca8b8(player, slot)->unk0;

        if (func_ov020_021c4a40(player, slot, 0x13ff) != 0 &&
            func_ov020_021c9e3c(player) != 0 &&
            Ov020_CountFreeMonsterZones(player) != 0) {
            UnkCard card = {0};

            card.bits.id = 0x14fa;
            card.bits.player = player;
            func_ov020_021ddc08(player, id, slot);
            func_ov020_02241118(player, &card.raw, 1, 0, 1);
            data_ov020_0228204c.unk9E8++;
            return 0;
        }
        data_ov020_0228204c.unk9E8++;
    }
    return 1;
}
