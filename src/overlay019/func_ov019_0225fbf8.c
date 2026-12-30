typedef unsigned short u16;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} CellAnimation;

typedef struct {
    int unk0;
    int unk4;
    char pad8[0x28];
    CellAnimation *unk30;
} Unk_0225fbf8;

extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern int func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov019_0225fbf8(Unk_0225fbf8 *arg0, void *arg1, int x, int y, int arg4, int frame) {
    Vec2 pos;

    pos.x = x << 12;
    pos.y = y << 12;
    CellAnimation_SetFrame(arg0->unk30, frame);
    func_0201c010(arg1, arg0->unk30->unk2c, &pos, 0, 0, 0, arg4 + 8, arg4, arg0->unk4, arg0->unk0 << 9, 0, 0);
}
