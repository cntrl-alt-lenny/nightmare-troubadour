typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    u8 pad0[0x2c];
    void *unk2C;
} CellAnimation;

typedef struct {
    u8 pad0[0x30];
    CellAnimation *unk30;
} Ov015Work;

extern Ov015Work data_ov015_0226a4a8;
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov015_02261a34(int x, int y, int frame) {
    CellAnimation *sprite = data_ov015_0226a4a8.unk30;
    Vec2 position;

    CellAnimation_SetFrame(sprite, frame + 10);
    position.x = x << 12;
    position.y = y << 12;
    func_0201c010((void *)1, sprite->unk2C, &position, 0, 0, 0, 0x10, 0, 0x80, 0, 0, 0);
}
