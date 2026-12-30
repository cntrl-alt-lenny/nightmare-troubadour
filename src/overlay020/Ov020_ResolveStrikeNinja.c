typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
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

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern int func_ov020_021c06bc(int player, int slot, int a);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveStrikeNinja(Ov020Effect *effect) {
    if (effect->category == 3) {
        int position;
        int controller;

        if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->card.unk0_13
                        + func_ov020_021ca8b8(effect->player, effect->slot)->card.unk0_22 * 2) {
            return 0;
        }
        if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC == 0) {
            return 0;
        }
        if (Ov020_RemoveSlotFromPlay(effect, effect->player, effect->slot, 0) != 0) {
            position = func_ov020_021ca8b8(effect->player, effect->slot)->unk8;
            controller = func_ov020_021c06bc(effect->player, effect->slot, 1);
            Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1,
                    (u16)((u8)effect->copy | ((u8)(position + controller * 2) << 8)));
        }
    }
    return 0;
}
