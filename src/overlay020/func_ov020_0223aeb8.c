typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

u16 func_ov020_0223aeb8(void) {
    return data_ov020_02282a4c.unk6e;
}
