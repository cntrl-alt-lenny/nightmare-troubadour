typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} Unk_10;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    Unk_10 *unk10[1];
} Unk_0225fb84;

extern void func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov022_0225f370(Unk_0225fb84 *arg0, void *arg1, int x, int y, int arg4, int arg5)
{
    Vec2 pos;

    pos.x = x << 12;
    pos.y = y << 12;
    func_0201c010(arg1, arg0->unk10[arg5]->unk2c, &pos, 0, 0, 0, arg4 + 8, arg4, arg0->unk4, arg0->unk0 << 9, 0, 0);
}
