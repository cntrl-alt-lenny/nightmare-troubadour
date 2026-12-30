typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_FindFreeMonsterZone(int player);
extern void func_ov020_021d55b8(u16 source, u16 destination);

int Ov020_ResolveMysticBox(Ov020Effect *effect) {
    int first, second;
    int player0, slot0, player1, slot1;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->choiceCount == 2) {
        first = Ov020_GetTargetSlot(effect, 0);
        second = Ov020_GetTargetSlot(effect, 1);
        player0 = (u8)first;
        slot0 = (u8)((u16)first >> 8);
        player1 = (u8)second;
        slot1 = (u8)((u16)second >> 8);
        switch (data_ov020_02280274.unk4a0) {
        case 0x80:
            if (Ov020_IsTargetStillThere(effect, 0, 0) && Ov020_IsTargetStillThere(effect, 1, 0) &&
                player0 != effect->player && player1 == effect->player) {
                Ov020_TryDestroySlot(effect, player0, slot0);
                return 0x7f;
            }
            return 0;
        case 0x7f:
            Ov020_QueueAddSlotEffect(player1, slot1, effect->id, 5, player0);
            if (Ov020_IsSlotUnaffectedByEffect(effect, player1, slot1) == 0) {
                if (func_ov020_021ca8b8(player0, slot0)->id != 0) {
                    slot0 = Ov020_FindFreeMonsterZone(player0);
                }
                if (slot0 >= 0) {
                    func_ov020_021d55b8(second, (u8)player0 | ((u8)slot0 << 8));
                }
            }
            return 0;
        }
    }
    return 0;
}
