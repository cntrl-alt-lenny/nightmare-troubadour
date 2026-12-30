typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    u8 pad8[0x1c - 0x8];
    int slot;
    int otherSlot;
    u8 pad24[0xb8 - 0x24];
    Ov020CardWord unkB8;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void func_ov020_021d7084(Ov020Effect *effect, int a);

int func_ov020_022115b8(Ov020Effect *effect) {
    int copy = effect->copy;

    if (copy == func_ov020_021ca8b8(effect->player, effect->slot)->card.unk0_13
                    + func_ov020_021ca8b8(effect->player, effect->slot)->card.unk0_22 * 2) {
        Ov020_DestroySlotBySourceId(effect->player, effect->slot, 0, 0);
    } else if (effect->player == gOv020_Battle.other && effect->slot == gOv020_Battle.otherSlot &&
            copy == gOv020_Battle.unkB8.unk0_13 + gOv020_Battle.unkB8.unk0_22 * 2) {
        func_ov020_021d7084(effect, 1);
    }
    return 0;
}
