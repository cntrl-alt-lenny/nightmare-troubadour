struct SoundEntry;

extern void func_ov015_0226171c(int value);
extern void func_ov015_02261764(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

int func_ov015_02260504(void) {
    func_ov015_0226171c(5);
    func_ov015_02261764();
    Sound_PlayEffect(0x3a, -1, 0, 1);
    return 1;
}
