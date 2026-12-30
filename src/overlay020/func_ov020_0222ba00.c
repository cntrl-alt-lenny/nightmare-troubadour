typedef struct Ov020Effect Ov020Effect;

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

int func_ov020_0222ba00(Ov020Effect *effect, Ov020SlotTest test) {
    int result = 0;
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            if (test(effect, player, slot) != 0) {
                result |= 1 << (slot + player * 16);
            }
        }
    }
    return result;
}
