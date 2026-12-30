typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_BG2OFS (*(volatile u32 *)0x04000018)

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    Vec2 unk0[2];
} PositionPair;

typedef struct {
    u8 unk0[2];
} FramePair;

typedef struct {
    u8 unk0[1];
} FrameSingle;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} CellAnimation;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 1;
    u32 unk0_2 : 1;
    u32 unk0_3 : 29;
    u8 pad4[0x10];
} Ov000Button;

typedef struct {
    char *unk0;
    u32 unk4_0 : 8;
    u32 unk4_8 : 1;
    u32 unk4_9 : 23;
} Entry;

typedef struct {
    u32 unk0_0 : 2;
    u32 unk0_2 : 4;
    u32 unk0_6 : 26;
    char pad4[0x4c];
} UnkScrollBar;

typedef struct {
    char pad0[0x80];
    CellAnimation *unk80;
    CellAnimation *unk84;
    CellAnimation *unk88;
    CellAnimation *unk8c;
    char pad90[0x14];
    CellAnimation *unka4;
    char pada8[0x14];
    CellAnimation *unkbc[2][10];
    char pad10c[0xc];
    Ov000Button unk118[5];
    CellAnimation *unk17c[6];
    char pad194[0x78];
    UnkScrollBar unk20c;
    Entry unk25c[40];
    char pad39c[0xd8];
    u32 unk474_0 : 1;
    u32 unk474_1 : 16;
    u32 unk474_17 : 15;
    u16 unk478;
    u8 unk47a;
    u8 unk47b;
    u32 unk47c_0 : 8;
    u32 unk47c_8 : 8;
    u32 unk47c_16 : 1;
    u32 unk47c_17 : 8;
    u32 unk47c_25 : 7;
    u8 unk480;
} Struct_ov017_02260770;

typedef struct {
    u8 pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

struct SoundEntry;

extern Struct_ov017_02260770 data_ov017_02260770;
extern Unk02094c60 data_02094c60;
extern Struct_02096fa8 data_02096fa8;
extern FrameSingle data_ov017_02260500;
extern FramePair data_ov017_02260504;
extern Vec2 data_ov017_0226050c;
extern Vec2 data_ov017_02260514;
extern PositionPair data_ov017_02260524;
extern PositionPair data_ov017_02260554;

extern int Ov000_IsFadeOver(void);
extern char *func_ov000_021b6458(Ov000Button *self);
extern void Ov000_FadeOut(int white, int frames);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_ov017_0225ea14(void);
extern void func_ov017_0225ed9c(void);
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern int func_0201c010(int arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);
extern void func_ov000_021b64ac(Ov000Button *button);
extern void Ov000_DrawButton(Ov000Button *button);
extern void func_ov000_021b671c(void *list);
extern int func_ov000_021b6cbc(UnkScrollBar *scrollBar);
extern u32 func_ov000_021b6bf8(UnkScrollBar *flags);
extern void func_ov017_0225f71c(int force);
extern void func_02019904(int arg0, int arg1);
extern int func_ov000_021b6bc8(void *);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern void Ov000_UpdateScreens(void);
extern void SpriteList_Send(int);
extern void SpriteList_Clear(int);

static inline void SetBg2Offset(int x, int y) {
    REG_BG2OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

int func_ov017_0225e38c(void) {
    Struct_ov017_02260770 *state = &data_ov017_02260770;
    int step = state->unk47c_17++;

    switch (step) {
    case 0:
        if (Ov000_IsFadeOver()) {
            step++;
        }
        break;
    case 1:
        if (func_ov000_021b6458(&state->unk118[0]) || (data_02094c60.unk44 & 2)) {
            Ov000_FadeOut(0, 0x10);
            Sound_PlayEffect(0x42, -1, 0, 1);
            step++;
        }
        break;
    case 2:
        if (Ov000_IsFadeOver()) {
            return 1;
        }
        break;
    }
    state->unk47c_17 = (u8)step;
    func_ov017_0225ea14();
    func_ov017_0225ed9c();
    {
        u32 i;
        CellAnimation *sprite = state->unk8c;
        PositionPair positions = data_ov017_02260554;
        FramePair frames = data_ov017_02260504;

        for (i = 0; i < 2; i++) {
            G2d_ApplyCellFrame(sprite, frames.unk0[i]);
            func_0201c010(1, sprite->unk2c, &positions.unk0[i], 0, 0, 0, 0, 0, 0x80, 0, 0, 0);
        }
    }
    {
        Ov000Button *button = state->unk118;
        u32 i;

        for (i = 0; i < 5; i++, button++) {
            func_ov000_021b64ac(button);
            Ov000_DrawButton(button);
        }
    }
    func_ov000_021b671c(&state->unk20c);
    if (state->unk47c_8 > 6) {
        int frame;
        UnkScrollBar *bar = &state->unk20c;
        CellAnimation *sprite = state->unk8c;
        Vec2 pos;

        pos.x = 0xe3000;
        pos.y = func_ov000_021b6cbc(bar) << 12;
        frame = 3;
        if (func_ov000_021b6bf8(bar) == 1) {
            frame = 4;
        }
        G2d_ApplyCellFrame(sprite, (u16)frame);
        func_0201c010(1, sprite->unk2c, &pos, 0, 0, 0, 0, 0, 0x80, 0, 0, 0);
    }
    func_ov017_0225f71c(0);
    {
        CellAnimation *sprite = state->unk88;
        int row = state->unk47b;
        int index = row - 1;

        if (row == 0) {
            SetBg2Offset(-15, 0x20);
        } else {
            int y = index * 20 + 0x37;
            Vec2 pos;

            pos.x = 0xf000;
            pos.y = y << 12;
            func_0201c010(1, sprite->unk2c, &pos, 0, 0, 0, 0, 0, 0x80, 0, 0, 0);
            SetBg2Offset(-15, -y);
        }
    }
    {
        int timer = state->unk480 + 1;

        if (timer > 0x3c) {
            if (state->unk474_1 < state->unk47c_8) {
                Entry *entry = &state->unk25c[state->unk474_1];

                entry->unk4_8 = 1;
                func_02019904(entry->unk4_0, 1);
            }
            timer = 0x3c;
        }
        state->unk480 = timer;
    }
    {
        int i;
        int first = func_ov000_021b6bc8(&state->unk20c);

        for (i = 0; i < 6u; i++) {
            CellAnimation *sprite = state->unk84;
            Vec2 pos = data_ov017_0226050c;
            int frame = state->unk25c[first + i].unk4_8;

            if (i >= state->unk47c_8) {
                break;
            }
            pos.y += (i * 20) << 12;
            G2d_ApplyCellFrame(sprite, (u16)frame);
            func_0201c010(1, sprite->unk2c, &pos, 0, 0, 0, 0, 0, 0x80, 0, 0, 0);
        }
    }
    {
        CellAnimation *cursor = state->unka4;
        Vec2 cursorPos;

        cursorPos.x = 0xd4000;
        cursorPos.y = 0xa5000;
        if (state->unk47c_16) {
            CellAnimation *sprite = state->unk8c;
            Vec2 pos = data_ov017_02260514;
            FrameSingle frame = data_ov017_02260500;

            G2d_ApplyCellFrame(sprite, frame.unk0[0]);
            func_0201c010(1, sprite->unk2c, &pos, 0, 0, 0, 1, 0, 0x80, 0, 0, 0);
            func_0201c010(2, cursor->unk2c, &cursorPos, 0, 0, 0, 0, 0, 0x80, 0, 0, 0);
        }
    }
    {
        Ov000Button *button = &state->unk118[1];

        if (state->unk47c_16) {
            button->unk0_0 = 1;
            button->unk0_1 = 1;
        } else {
            button->unk0_0 = 0;
            button->unk0_1 = 0;
        }
    }
    if (data_02096fa8.unk4_0 != 0) {
        int i;

        for (i = 0; i < 2; i++) {
            CellAnimation *sprite = state->unkbc[i][i + (data_02096fa8.unk4_0 - 1) * 2];
            PositionPair positions = data_ov017_02260524;
            u8 frames[2] = {0, 0};

            G2d_ApplyCellFrame(sprite, frames[i]);
            func_0201c010(i == 0 ? 1 : 2, sprite->unk2c, &positions.unk0[i], 0, 0, 0, 1, 0, 0x5800, 0x200, 0, 0);
        }
    }
    NNS_G2dTickCellAnimation(state->unk80, 0x1000);
    NNS_G2dTickCellAnimation(state->unk84, 0x1000);
    NNS_G2dTickCellAnimation(state->unk88, 0x1000);
    NNS_G2dTickCellAnimation(state->unka4, 0x1000);
    {
        u32 i;

        for (i = 0; i < 6; i++) {
            NNS_G2dTickCellAnimation(state->unk17c[i], 0x1000);
        }
    }
    Ov000_UpdateScreens();
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    return 0;
}
