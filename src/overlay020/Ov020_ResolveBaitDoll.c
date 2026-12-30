typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 4;
    u16 unk4_4 : 1;
    u16 unk4_5 : 11;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4A0;
} UnkState;

extern UnkState data_ov020_02280274;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_FlipCardByEffect(const Ov020Effect *effect, int player, int slot, int checkFlip);
extern void func_ov020_021ddb08(int player, u16 card);
extern void Ov020_QueueWait(int threshold);
extern u32 Card_GetType(int id);
extern int func_ov020_021ef124(int player, int slot, int id);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_021dff9c(u32 packed, int copy);
extern int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_ReturnSlotToDeck(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveBaitDoll(Ov020Effect *effect) {
    int player, slot;
    int id;
    int owner;
    int target;

    switch (data_ov020_02280274.unk4A0) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            target = Ov020_GetTargetSlot(effect, 0);
            player = (u8)target;
            slot = (u8)((u16)target >> 8);
            id = func_ov020_021ca8b8(player, slot)->id;
            if (id != 0 && func_ov020_021ca8b8(player, slot)->unkC == 0) {
                Ov020_FlipCardByEffect(effect, player, slot, 0);
                func_ov020_021ddb08(player, id);
                Ov020_QueueWait(0x1e);
                if (Card_GetType(id) == 0x17 && effect->unk4_4 == 0) {
                    if (func_ov020_021ef124(player, slot, id)) {
                        func_ov020_021ddc08(player, id, slot);
                        func_ov020_021dff9c((((unsigned int)player << 31) & 0x80000000)
                                        | ((slot << 16) & 0x1f0000) | (id & 0xffff),
                                (u16)(func_ov020_021ca8b8(player, slot)->player
                                        + func_ov020_021ca8b8(player, slot)->index * 2));
                    } else {
                        return 0x7f;
                    }
                } else {
                    Ov020_FlipCardByEffect(effect, player, slot, 0);
                }
            }
        }
        return 0x64;
    case 0x7f:
        target = Ov020_GetTargetSlot(effect, 0);
        Ov020_TryDestroySlot(effect, (u8)target, (u8)((u16)target >> 8));
        return 0x64;
    case 0x64:
        if (func_ov020_021ca8b8(effect->player, effect->slot)->id != 0) {
            owner = func_ov020_021ca8b8(effect->player, effect->slot)->player;
            Ov020_ReturnSlotToDeck(effect, effect->player, effect->slot);
            Ov020_QueueDeckShuffle(owner);
        }
        return 0;
    default:
        return 0;
    }
}
