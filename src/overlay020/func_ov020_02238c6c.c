typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void func_ov020_02238c6c(int value) {
    Ov020_StartPlayerRequest(data_ov020_0228204c.unk9b0, 16, (u16)value, 0);
}
