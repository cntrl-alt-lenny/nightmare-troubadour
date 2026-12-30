typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2_0 : 1;
    u16 unk2_1 : 15;
} UnkCard;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern void Ov020_QueueAddPlayerEffect(int player, int id, int arg2, int arg3);
extern void Ov020_ResolveNegateAndDestroyEffect(UnkCard *card, u16 *arg1);

int Ov020_ResolveCursedSealOfTheForbiddenSpell(UnkCard *card, u16 *arg1) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        Ov020_QueueAddPlayerEffect(1 - card->unk2_0, card->unk0, 5, *arg1);
        return 0x7f;
    case 0x7f:
        Ov020_ResolveNegateAndDestroyEffect(card, arg1);
        break;
    }
    return 0;
}
