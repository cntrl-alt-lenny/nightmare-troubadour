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
    int unk8;
    int unkc;
    CellAnimation *unk10[2];
    void *unk18;
    void *unk1c;
} Unk_021c7b80;

extern void func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov021_02261ebc(Unk_021c7b80 *arg0, void *arg1, int x, int y, int arg4, int arg5) {
    Vec2 pos;

    pos.x = x << 12;
    pos.y = y << 12;
    func_0201c010(arg1, arg0->unk10[arg5]->unk2c, &pos, 0, 0, 0, arg4 + 8, arg4, arg0->unk4,
                  arg0->unk0 < 0 ? -arg0->unk0 << 5 : arg0->unk0 << 9, 0, 0);
}
