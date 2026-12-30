typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} CellAnimation;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    CellAnimation *unk10;
} Unk_021c7a10;

typedef struct {
    char pad0[0x4c];
    int unk4c;
    char pad50[0x10];
    int unk60;
    char pad64[4];
    int unk68;
    int unk6c;
    int unk70[22];
    char unkc8[0x404];
    Unk_021c7a10 unk4cc;
} Struct_ov000_0225dcc4;

extern Struct_02096fa8 data_02096fa8;
extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;

extern int func_ov000_021c6628(int arg0);
extern void *func_020060f0(int arg0, int arg1);
extern void MIi_CpuCopy16(const void *src, void *dst, unsigned int size);
extern void func_ov000_021c7a10(Unk_021c7a10 *arg0, void *arg1, int x, int y, int arg4, int frame);

void func_ov000_021c6338(void) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int i;
    int x;
    int column;
    int cell;

    if (data_02096fa8.unk4_0 == 0) {
        for (i = 0; i < state->unk68; i++) {
            if (state->unkc8[i * 2] != 0
                && (u16)((u8)state->unkc8[i * 2 + 1] | ((u8)state->unkc8[i * 2] << 8)) != 0x8140) {
                Sprite sprite;

                sprite.attr = 9 | 0x40000000 | ((func_ov000_021c6628(i) & 0x1ff) << 16);
                sprite.tile = i * 128 / 128;
                MIi_CpuCopy16(&sprite, func_020060f0(2, 0), 6);
            } else {
                func_ov000_021c7a10(&state->unk4cc, (void *)2, func_ov000_021c6628(i) + 2, 11, 1, 0x17);
            }
        }
        if ((state->unk4c & 0x10) == 0) {
            return;
        }
        func_ov000_021c7a10(&state->unk4cc, (void *)2, func_ov000_021c6628(state->unk60) + 2, 0x16, 1, 9);
        return;
    }
    x = func_ov000_021c6628(0);
    if (state->unk4c & 0x10) {
        func_ov000_021c7a10(&state->unk4cc, (void *)2, func_ov000_021c6628(state->unk60) + 2, 10, 0, 9);
    }
    for (column = 0; column < state->unk68; column++) {
        if (state->unkc8[column] != 0) {
            Sprite sprite;

            sprite.attr = 9 | 0x40000000 | ((x & 0x1ff) << 16);
            sprite.tile = column * 128 / 128;
            MIi_CpuCopy16(&sprite, func_020060f0(2, 10), 6);
        }
        x += state->unk70[column];
    }
    for (cell = 0; cell < state->unk68 / 2; cell++) {
        func_ov000_021c7a10(&state->unk4cc, (void *)2, func_ov000_021c6628(0) + cell * 12, 12, 1, 0x17);
    }
}
