typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

extern UnkState data_ov020_02280274;
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_CountInDeck(int player, int cardId);
extern int func_ov020_021c3160(int player, int cardId);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int func_ov020_021e78d0(Ov020Effect *effect, int player, int slot);
extern int Ov020_FindFreeSpellZone(int player);
extern int func_ov020_021dba28(int player, int cardId, int slot);
extern void func_ov020_021d66d0(int player, u16 source, u16 target);
extern int func_ov020_021ee454(void);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveEquipFromDeck(Ov020Effect *effect) {
    int target = Ov020_GetTargetSlot(effect, 0);

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountInDeck(effect->player, 0x13ea) == 0
                || func_ov020_021c3160(effect->player, 0x13ea) == 0
                || Ov020_IsTargetStillThere(effect, 0, 0) == 0
                || func_ov020_021e78d0(effect, (u8)target, (u8)((u16)target >> 8)) == 0) {
            return 0x78;
        }
        return 0x7f;
    case 0x7f: {
        int slot = Ov020_FindFreeSpellZone(effect->player);

        data_ov020_02280274.unk4a4 = slot;
        func_ov020_021dba28(effect->player, 0x13ea, slot);
        return 0x7e;
    }
    case 0x7e:
        func_ov020_021d66d0(effect->player,
                (u16)((u8)effect->player | ((u8)data_ov020_02280274.unk4a4 << 8)), (u16)target);
        return 0x7d;
    case 0x7d:
        func_ov020_021ee454();
        return 1;
    case 0x78:
        func_ov020_021dbd6c(effect->player, 0x13ea, 0, 0);
        return 1;
    case 1:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
