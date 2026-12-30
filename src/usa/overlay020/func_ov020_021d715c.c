typedef struct Ov020Effect Ov020Effect;

extern int func_ov020_021d71e0(Ov020Effect *effect, int player, int slot, int destroys);

unsigned int func_ov020_021d715c(Ov020Effect *effect, unsigned int mask, int destroys) {
    int player;
    int slot;
    unsigned int result = 0;
    int base;

    for (player = 0, base = 0; player < 2; player++, base += 16) {
        for (slot = 0; slot <= 10; slot++) {
            unsigned int bit = 1 << (slot + base);

            if (mask & bit) {
                if (func_ov020_021d71e0(effect, player, slot, destroys) != 0) {
                    result |= bit;
                }
            }
        }
    }
    return result;
}
