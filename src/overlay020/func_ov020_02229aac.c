typedef unsigned int u32;

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern void func_ov020_021d3e0c(int player, int slot, int amount);

void func_ov020_02229aac(int player) {
    int slot;

    for (slot = 0; slot <= 4; slot++) {
        if (Ov020_IsCardActiveAt(player, slot, 0x144d) != 0) {
            func_ov020_021d3e0c(player, slot, 1);
        }
    }
}
