typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
} UnkState;

extern UnkState data_ov020_02280274;

int func_ov020_022064a8(int player, int area) {
    if (player == data_ov020_02280274.unk484->player && area == 0xb) {
        return 0x800;
    }
    return 0;
}
