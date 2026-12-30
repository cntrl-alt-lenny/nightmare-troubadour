typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} UnkCard;

typedef struct {
    UnkCard card;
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
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_02241118(int player, u32 *card, int unk2, int unk3, int unk4);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_02234db0(int turnPlayer) {
    while (data_ov020_0228204c.unk9E8 < 10) {
        int player = turnPlayer ^ (data_ov020_0228204c.unk9E8 / 5);
        int slot = data_ov020_0228204c.unk9E8 % 5;
        int id = func_ov020_021ca8b8(player, slot)->card.id;

        /* the original looks the slot up a second time and ignores the result */
        func_ov020_021ca8b8(player, slot);
        if (func_ov020_021c4a40(player, slot, 0x12a0) && Ov020_SlotHasEffect(player, slot, 0x12a0)
                && Ov020_FindFreeMonsterZone(player) >= 0 && Ov020_CanSpecialSummon(player)) {
            UnkCard card = {0};

            card.id = 0x13fb;
            card.player = player;
            func_ov020_021ddc08(player, id, slot);
            func_ov020_02241118(player, (u32 *)&card, 1, 0, 1);
            Ov020_QueueRemoveSlotEffect(player, slot, 0x12a0, 1);
            return 0;
        }
        data_ov020_0228204c.unk9E8++;
    }
    return 1;
}
