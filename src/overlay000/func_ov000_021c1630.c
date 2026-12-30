typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} Sprite;

typedef struct {
    char pad0[8];
    Sprite *unk8[26];
    char pad70[8];
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    char pad88[0x10];
    u32 unk98_0 : 8;
    u32 unk98_8 : 4;
    u32 unk98_12 : 5;
    u32 unk98_17 : 2;
    u32 unk98_19 : 5;
    u32 unk98_24 : 3;
    u32 unk98_27 : 1;
    u32 unk98_28 : 1;
    u32 unk98_29 : 1;
    u32 unk98_30 : 2;
} Portrait;

extern void func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov000_021c1630(Portrait *portrait) {
    Vec2 position;
    int first;
    int i;

    if (!portrait->unk98_27) {
        return;
    }
    first = portrait->unk98_8 * 3;
    position.x = portrait->unk80 + 0x80000;
    position.y = portrait->unk84 + 0x60000;
    for (i = first; i < first + 3; i++) {
        if (portrait->unk8[i] != 0) {
            func_0201c010((void *)2, portrait->unk8[i]->unk2c, &position, (u16)i, 0, 0,
                portrait->unk98_19, portrait->unk98_17, portrait->unk78, portrait->unk7c, 0, 0);
        }
    }
}
