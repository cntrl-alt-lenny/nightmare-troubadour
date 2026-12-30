typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xa50];
    int unkA50;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
    u16 unk6E;
    u16 unk70;
    u16 unk72;
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_CanTribute(int player, int a, int b);

int func_ov020_0223c424(int player, int area, int index) {
    int slot = area + index;

    if (slot <= 4 && Ov020_CanTribute(data_ov020_0228204c.unkA50, player, slot) != 0) {
        if (data_ov020_02282a4c.unk70 != (u16)((u8)player | ((u8)slot << 8))) {
            return 0x800;
        }
    }
    return 0;
}
