typedef unsigned char u8;
typedef struct Ov020Effect Ov020Effect;

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4bc];
    int unk4bc;
} UnkState;

extern UnkState data_ov020_02280274;

int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test) {
    int count = 0;
    int player;
    int slot;

    data_ov020_02280274.unk4bc = 0;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            if (test(effect, player, slot) != 0) {
                count++;
            }
        }
    }
    return count;
}
