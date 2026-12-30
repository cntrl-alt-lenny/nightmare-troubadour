typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 3;
    u16 unk4_3 : 1;
    u16 unk4_4 : 1;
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
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_021dbb04(int player, int copy, int flags);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveDifferentDimensionCapsule(Ov020Effect *effect) {
    int copy;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            effect->unk4_3 = 1;
            return 0;
        }
        func_ov020_021b8a00(effect->player, 0x5e);
        return 0x7f;
    case 0x7f:
        func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        copy = Ov020_GetChosenListCard()->unk0_13 + Ov020_GetChosenListCard()->unk0_22 * 2;
        func_ov020_021dbb04(effect->player, copy, 0x80);
        if (effect->copy == func_ov020_021ca8b8(effect->player, effect->slot)->card.unk0_13
                        + func_ov020_021ca8b8(effect->player, effect->slot)->card.unk0_22 * 2) {
            Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3, copy);
        }
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
