typedef unsigned char u8;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2C;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int Ov020_StartCocoonOfEvolution(void) {
    Ov020_QueueSetPlayerFlag(data_ov020_0228204c.unkA2C, 17, 1);
    return 1;
}
