typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_022289fc(void) {
    int player, slot, pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9b0 ^ pass;
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_021c4a40(player, slot, 0x1645)) {
                if (Ov020_CountInGraveByExactId(player, 0xfb7) == 0 ||
                        Ov020_CountInGraveByExactId(player, 0xfb8) == 0 ||
                        Ov020_CountInGraveByExactId(player, 0xfb9) == 0 ||
                        Ov020_CountInGraveByExactId(player, 0xfba) == 0 ||
                        Ov020_CountInGraveByExactId(player, 0xfbb) == 0) {
                    Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                    return 1;
                }
            }
        }
    }
    return 0;
}
