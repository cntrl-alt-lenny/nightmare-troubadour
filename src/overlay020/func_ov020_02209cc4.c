typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

extern UnkState data_ov020_02280274;
/* Empty parameter list: the definition takes only the effect, but this caller keeps r1 intact up to
 * the call, so it passes its second parameter on as well. */
extern int Ov020_CanActivateMiracleDig(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern UnkCard *func_ov020_021b9a04(int index);
extern void func_ov020_021d483c(int player, int copy);

int func_ov020_02209cc4(Ov020Effect *effect, Ov020Effect *previous) {
    int i;

    if (effect->unk4_2) {
        return 0;
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateMiracleDig(effect, previous) == 0) {
            return 0;
        }
        data_ov020_02280274.resolveResult--;
        /* fall through */
    case 0x7f:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        func_ov020_021b8a00(effect->player, 0x5a);
        return 0x7e;
    case 0x7e:
        func_ov020_021b9ef0(effect->player, 9, effect->id, 0);
        return 0x7d;
    case 0x7d:
        for (i = 0; i < 3; i++) {
            UnkCard *card = func_ov020_021b9a04(i + 1);
            func_ov020_021d483c(effect->player, card->player + (card->index << 1));
        }
        return 0;
    }
    return 0;
}
