typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9b8];
    u32 phase;
} Ov020Duel;

extern Ov020Duel data_ov020_0228204c;

int Ov020_CanActivateAFeintPlan(void) {
    return data_ov020_0228204c.phase <= 3;
}
