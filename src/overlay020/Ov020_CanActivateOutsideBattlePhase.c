typedef unsigned char u8;

typedef struct {
    u8 pad0[0x9b8];
    int unk9B8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

int Ov020_CanActivateOutsideBattlePhase(void) {
    return data_ov020_0228204c.unk9B8 != 3;
}
