typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_CannotChangeControl(int x);
extern int func_ov020_021c06bc(int player, int slot, int a);
extern int Ov020_FindFreeMonsterZone(int player);
extern int func_ov020_021bea3c(int player, int slot);
extern int Ov020_FindFreeSpellZone(int player);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void func_ov020_021d55b8(u16 source, u16 destination);

int func_ov020_021d6c40(int player, int slot) {
    int controller;
    int freeSlot;

    if ((~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
            (func_ov020_021ca8b8(player, slot)->unkC &
             ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) != 0) {
        if (Card_CannotChangeControl(func_ov020_021ca8b8(player, slot)->unk0) != 0) {
            return 0;
        }
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 != 0) {
        controller = func_ov020_021c06bc(player, slot, 0);
        if (controller != player) {
            freeSlot = Ov020_FindFreeMonsterZone(controller);
            if (func_ov020_021bea3c(player, slot) != 0) {
                if (Ov020_FindFreeSpellZone(1 - player) < 0) {
                    freeSlot = -1;
                }
            }
            if (freeSlot == -1) {
                Ov020_DestroySlotBySourceId(player, slot, 1, 0);
            } else {
                func_ov020_021d55b8((u16)((u8)player | ((u8)slot << 8)),
                        (u16)((u8)controller | ((u8)freeSlot << 8)));
            }
            return 1;
        }
    }
    return 0;
}
