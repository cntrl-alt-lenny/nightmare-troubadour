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
extern int func_ov020_02221abc(Ov020Effect *effect, int player, int arg2, int slot);

int func_ov020_02221934(int player, int arg1, int slot) {
    return func_ov020_02221abc(data_ov020_02280274.unk484, player, arg1, slot) ? 0x800 : 0;
}
