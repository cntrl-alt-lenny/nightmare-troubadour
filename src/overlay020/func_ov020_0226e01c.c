typedef struct {
    char pad0[0xc];
    int turnPlayer;
    int phase;
    char pad14[4];
    int playerScale;
    char pad1c[0x30];
    int changeTimer;
    char pad50[0x10];
    int resultBanner;
} Ov020DuelStatus;

int func_ov020_0226e01c(Ov020DuelStatus *status) {
    int frame = status->resultBanner;

    if (frame != 0 && frame < 0x60) {
        return 1;
    }
    if (status->changeTimer > 0 || status->playerScale > 0) {
        return 1;
    }
    return 0;
}
