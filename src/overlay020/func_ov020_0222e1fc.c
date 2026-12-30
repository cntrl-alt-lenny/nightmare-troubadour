typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9ec];
    int unk9EC;
    int unk9F0;
    int unk9F4;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x10];
    int unk10;
    u8 pad14[0x14];
} Unk_0227f948;

typedef struct {
    int unk0;
    int unk4;
    u8 pad8[0x10];
    int unk18;
    int unk1C;
    int unk20;
} Ov020Battle;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_0227f948 data_ov020_0227f948[];
extern Ov020Battle gOv020_Battle;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_021d5df0(int a, int b, int c, int d, int unused);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int Ov020_ReturnSlotToDeckBySourceId(int player, int slot, int opposingEffect, u16 sourceCardId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_02235b28(void);
extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
extern int func_ov020_021c1980(int player, int slot, int mode);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

int func_ov020_0222e1fc(int player) {
    int opponent = gOv020_Battle.unk4;
    Unk_0227f948 *own = &data_ov020_0227f948[player];
    Unk_0227f948 *other = &data_ov020_0227f948[1 - player];

    switch (data_ov020_0228204c.unk9F0) {
    case 0:
        if (func_ov020_021ca8b8(player, gOv020_Battle.unk1C)->id == 0x14d6 &&
            Ov020_SlotHasEffect(player, gOv020_Battle.unk1C, 0x14d6)) {
            Ov020_QueueRemoveSlotEffect(player, gOv020_Battle.unk1C, 0x14d6, 0);
            if (func_ov020_021ca8b8(player, gOv020_Battle.unk1C)->unk8 == 0) {
                func_ov020_021ddc08(player, own->unk10, gOv020_Battle.unk1C);
                func_ov020_021d5df0(player, gOv020_Battle.unk1C, 0, 0, 0x14d6);
            }
        }
        if (Ov020_SlotHasEffect(opponent, gOv020_Battle.unk20, 0x129c)) {
            Ov020_QueueRemoveSlotEffect(opponent, gOv020_Battle.unk20, 0x129c, 0);
            if (func_ov020_021ca8b8(opponent, gOv020_Battle.unk20)->unk8 != 0) {
                func_ov020_021ddc08(opponent, other->unk10, gOv020_Battle.unk20);
                func_ov020_021d5df0(opponent, gOv020_Battle.unk20, 0, 0, 0x129c);
            }
        }
        if (Ov020_SlotHasEffect(opponent, gOv020_Battle.unk20, 0x170d)) {
            Ov020_QueueShowCardEffect(player, 0x170d);
            Ov020_DestroySlotBySourceId(opponent, gOv020_Battle.unk20, 1, 0x170d);
        }
        if (Ov020_SlotHasEffect(player, gOv020_Battle.unk1C, 0x170d)) {
            Ov020_QueueShowCardEffect(opponent, 0x170d);
            Ov020_DestroySlotBySourceId(player, gOv020_Battle.unk1C, 1, 0x170d);
        }
        if (Ov020_SlotHasEffect(player, gOv020_Battle.unk1C, 0x1749)) {
            func_ov020_021ddc08(opponent, other->unk10, gOv020_Battle.unk20);
            Ov020_ReturnSlotToDeckBySourceId(player, gOv020_Battle.unk1C, 1, 0x1749);
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 1:
        Ov020_QueueCommand(0x1d, 0, 0, 0);
        if (func_ov020_02235b28()) {
            data_ov020_0228204c.unk9EC = 0xc;
            data_ov020_0228204c.unk9F0 = 0;
            data_ov020_0228204c.unk9F4 = 0;
            return 0;
        }
        if (func_ov020_021bc208(player, gOv020_Battle.unk1C, 0x16cb, 4) &&
            !((func_ov020_021ca8b8(player, gOv020_Battle.unk1C)->unk14 >> 22) & 1) &&
            func_ov020_021c1980(player, gOv020_Battle.unk1C, 1)) {
            Ov020_QueueAddSlotEffect(player, gOv020_Battle.unk1C, 0x16cb, 4, 0);
            data_ov020_0228204c.unk9EC = 2;
            data_ov020_0228204c.unk9F0 = 0;
            gOv020_Battle.unk18 = 1;
            Ov020_StartScreenCommand(0xb, gOv020_Battle.unk1C, 1 - gOv020_Battle.unk0, -1);
            return 0;
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    default:
        data_ov020_0228204c.unk9EC = 1;
        data_ov020_0228204c.unk9F0 = 0;
        return 0;
    }
}
