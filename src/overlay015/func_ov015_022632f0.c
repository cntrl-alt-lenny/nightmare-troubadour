typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    u8 pad0[0x2c];
    void *unk2c;
} CellAnimation;

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 unk0_7 : 9;
    u32 unk0_16 : 9;
    u32 unk0_25 : 7;
    u8 pad4[2];
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
} Ov015Button;

extern CellAnimation *data_ov015_0226a4d8[];
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern void func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

int func_ov015_022632f0(Ov015Button *button) {
    CellAnimation *sprite = data_ov015_0226a4d8[button->unk6];
    int frame = button->unk7;
    int selected = 0;
    u8 *offset;
    Vec2 pos;

    pos.x = button->unk0_7 << 12;
    pos.y = button->unk0_16 << 12;
    if (button->unk0_3 == 1) {
        selected = 1;
    }
    if (button->unk7 != 0xff) {
        G2d_ApplyCellFrame(sprite, frame);
    }
    offset = &button->unk9;
    if (selected) {
        if (*offset < 0x80) {
            *offset += 0x20;
        }
    } else {
        if (*offset != 0) {
            *offset -= 0x20;
        }
    }
    pos.y -= (*offset * 10 / 128) << 12;
    func_0201c010((void *)1, sprite->unk2c, &pos, 0, 0, 0, 0x10, 0, 0x80, 0, 0, 0);
    if (selected) {
        G2d_ApplyCellFrame(sprite, 8);
        func_0201c010((void *)1, sprite->unk2c, &pos, 0, 0, 0, 0x10, 0, 0x80, 0, 0, 0);
    }
    return 0;
}
