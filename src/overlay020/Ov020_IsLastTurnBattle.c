typedef unsigned char u8;

typedef struct {
    u8 pad0[0x9f8];
    int unk9f8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

int Ov020_IsLastTurnBattle(void) {
    return data_ov020_0228204c.unk9f8 == 6;
}
