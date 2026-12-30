typedef struct {
    char pad0[0xc];
    int turnPlayer;
    int phase;
    char pad14[4];
    int playerScale;
    int lifePoints[2];
    char pad24[8];
    int faces[2];
    int faceTicks[2];
} Ov020DuelStatus;

extern void func_ov020_0226e5d8(Ov020DuelStatus *status, int player, int face);

void func_ov020_0226e284(Ov020DuelStatus *status, int player, int face) {
    if (face != status->faces[player]) {
        func_ov020_0226e5d8(status, player, face);
    }
    status->faceTicks[player] = 0x3c;
}
