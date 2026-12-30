typedef struct {
    char pad0[0x2c];
    int actions[5];
    int unk40[5];
} Unk_0226a898;

struct SoundEntry;

extern void func_ov020_0226a7bc(Unk_0226a898 *menu, int index);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov020_0226a898(Unk_0226a898 *menu, int index) {
    if (menu->unk40[index] < 0) {
        return;
    }
    func_ov020_0226a7bc(menu, index);
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
