typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2 : 4;
    u16 unk2_4 : 12;
    u16 unk4;
} Unk_021c61e8_a;

typedef struct {
    int unk0;
    int unk4;
} Unk_021c61e8_b;

int func_ov020_021c61e8(Unk_021c61e8_a *a, Unk_021c61e8_b *b) {
    if (a->unk2 < 6u && a->unk0 == 0x18d9) {
        if ((a->unk4 & 0xff) == b->unk0) {
            b->unk4 = (a->unk4 >> 8) & 0xff;
        }
    }
    return 0;
}
