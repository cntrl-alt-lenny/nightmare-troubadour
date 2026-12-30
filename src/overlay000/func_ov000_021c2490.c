extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

int func_ov000_021c2490(int *args) {
    Sound_PlayEffect(args[1], -1, 0, 1);
    return 1;
}
