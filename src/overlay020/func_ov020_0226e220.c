typedef struct {
    char pad0[0xc];
    int turnPlayer;
    int phase;
    char pad14[4];
    int playerScale;
} Ov020DuelStatus;

extern void func_ov020_0226e3c0(Ov020DuelStatus *status, int phase);

void func_ov020_0226e220(Ov020DuelStatus *status, int player, int phase) {
    int previous = status->turnPlayer;

    if (previous != player) {
        int first = (previous < 0) ? 1 : 0;

        status->playerScale = 0x100 - (first << 7);
        status->turnPlayer = player;
        status->phase = 7;
    }
    if (status->phase == phase) {
        return;
    }
    status->phase = phase;
    func_ov020_0226e3c0(status, status->phase);
}
