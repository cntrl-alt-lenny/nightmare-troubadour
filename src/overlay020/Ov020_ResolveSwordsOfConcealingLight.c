typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_021d595c(int player, int slot, u16 id, int opposing);

int Ov020_ResolveSwordsOfConcealingLight(Ov020Effect *effect) {
    int i;

    for (i = 0; i < 2; i++) {
        int player = data_ov020_0228204c.unk9B0 ^ i;
        int slot;

        for (slot = 0; slot <= 10; slot++) {
            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                func_ov020_021d595c(player, slot, effect->id, player != effect->player);
            }
        }
    }
    return 0;
}
