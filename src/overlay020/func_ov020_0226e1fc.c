typedef struct {
    char pad0[0xc];
    int turnPlayer;
    int phase;
    char pad14[4];
    int playerScale;
    int lifePoints[2];
    char pad24[0x18];
    int remaining[2];
    char pad44[8];
    int changeTimer;
    int changeMode;
} Ov020DuelStatus;

void func_ov020_0226e1fc(Ov020DuelStatus *status, int player, int target) {
    status->remaining[player] = target - status->lifePoints[player];
    status->changeMode = 5;
    status->changeTimer = 0x80;
}
