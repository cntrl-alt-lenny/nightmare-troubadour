typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    char pad0[8];
    int active;
    char padc[0x20];
    void *cell;
} CellAnimation;

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 x : 9;
    u32 y : 9;
    u32 unk0_25 : 7;
    char pad4[2];
    u8 unk6;
    u8 unk7;
} Button;

extern CellAnimation *data_ov015_0226bdc4[];
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern void func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

int func_ov015_02269668(Button *button) {
    Vec2 position;
    CellAnimation *sprite = data_ov015_0226bdc4[button->unk6];
    u16 frame = button->unk7;
    int pressed = 0;

    position.x = button->x << 12;
    position.y = button->y << 12;
    if (button->unk0_3 == 1) {
        pressed = 1;
        if (frame == 5) {
            frame++;
        }
    }
    if (button->unk7 != 0xff) {
        G2d_ApplyCellFrame(sprite, frame);
    } else if (pressed) {
        sprite->active = 1;
    } else {
        sprite->active = 0;
    }
    if (pressed) {
        position.y += 0x1000;
    }
    func_0201c010((void *)1, sprite->cell, &position, 0, 0, 0, 0, 0, 0x80, 0, 0, 0);
    return 0;
}
