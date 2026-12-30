typedef unsigned char u8;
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
    Vec2 unk0[5];
} Vec2Table;

typedef struct {
    u8 unk0[5];
} ByteTable;

extern const Vec2Table data_ov016_02268e08;
extern const ByteTable data_ov016_02268584;
extern CellAnimation *data_ov016_02269800[];
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov016_022624f4(int kind, int a, int b, int c) {
    CellAnimation *sprite = data_ov016_02269800[kind];
    Vec2Table sizes = data_ov016_02268e08;
    ByteTable values = data_ov016_02268584;
    Vec2 *size = &sizes.unk0[kind];
    Vec2 position;

    CellAnimation_SetFrame(sprite, c);
    position.x = a << 12;
    position.y = b << 12;
    func_0201c010((void *)1, sprite->unk2c, &position, 0, 0, 0, values.unk0[kind], 0,
        size->x, size->y, 0, 0);
}
