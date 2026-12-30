typedef unsigned short u16;

typedef struct {
    int unk0;
    int unk4;
} Ov000Obj;

typedef struct {
    char pad0[4];
    u16 unk4;
} Unk_0225f6a0_8;

typedef struct {
    int unk0;
    int unk4;
    Unk_0225f6a0_8 *unk8;
} Unk_0225f6a0_20;

typedef struct {
    int unk0;
    char pad4[0xc];
    Ov000Obj unk10;
    char pad18[8];
    Unk_0225f6a0_20 *unk20;
    char pad24[0x40];
} Unk_0225f6a0;

typedef struct {
    char pad0[4];
    int unk4;
    int unk8;
    char padC[0x4c];
    int unk58;
    char pad5c[0x28];
    int unk84;
    char pad88[0x44];
    Unk_0225f6a0 unkCC[2];
} Unk_ov021_022622e0;

extern Unk_ov021_022622e0 data_ov021_022622e0;
extern void func_ov021_0225f6a0(Unk_0225f6a0 *arg0, int x, int y, int frame, int flipped);

void func_ov021_0225f2b8(void)
{
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;

    switch (work->unk4) {
    case 9: {
        int offset;

        if (work->unk8 == 0) {
            return;
        }
        offset = 0x100 - work->unk8;
        func_ov021_0225f6a0(&work->unkCC[0], 0x55, offset + 0x60, 0, 0);
        func_ov021_0225f6a0(&work->unkCC[1], 0xaa, 0x60 - offset, 0, 1);
        return;
    }
    case 10: {
        int frame = work->unk8 * 0x5a / 256;

        func_ov021_0225f6a0(&work->unkCC[0], 0x55, 0x60, frame, 0);
        func_ov021_0225f6a0(&work->unkCC[1], 0xaa, 0x60, frame, 1);
        return;
    }
    case 11:
        func_ov021_0225f6a0(&work->unkCC[0], 0x55, 0x60, 0x1e, 0);
        func_ov021_0225f6a0(&work->unkCC[1], 0xaa, 0x60, 0x1e, 1);
        return;
    case 12:
        switch (work->unk58) {
        case 0: {
            int time = work->unk8;
            int offset;

            if (time >= 0x40) {
                time = 0x40;
            }
            offset = 8 - time / 8;
            func_ov021_0225f6a0(&work->unkCC[0], offset + 0x55, 0x60, 0x1e, 0);
            func_ov021_0225f6a0(&work->unkCC[1], 0xaa - offset, 0x60, 0x1e, 1);
            return;
        }
        case 1: {
            int time = work->unk8;
            int near = time < 0x40 ? time : 0x40;
            int offset = 8 - near / 8;

            func_ov021_0225f6a0(&work->unkCC[0], offset + 0x55, 0x60, 0x1e, 0);
            func_ov021_0225f6a0(&work->unkCC[1], time + 0xa2, 0x60, 0x5a - time * 0x5a / 256, 1);
            return;
        }
        case -1: {
            int time = work->unk8;
            int near = time < 0x40 ? time : 0x40;

            func_ov021_0225f6a0(&work->unkCC[0], 0x55 - (time - 8), 0x60, 0x5a - time * 0x5a / 256, 0);
            func_ov021_0225f6a0(&work->unkCC[1], 0xaa - (8 - near / 8), 0x60, 0x1e, 1);
            return;
        }
        }
        return;
    case 13: {
        int frame = (0x100 - work->unk8) * 0x1e / 256;

        func_ov021_0225f6a0(&work->unkCC[0], 0x55, 0x60, frame, 0);
        func_ov021_0225f6a0(&work->unkCC[1], 0xaa, 0x60, frame, 1);
        return;
    }
    case 15:
        work->unk8 = (work->unk84 - 0x80) * 2;
        /* fall through */
    case 14: {
        int offset = work->unk8;

        switch (work->unk58) {
        case 0:
            func_ov021_0225f6a0(&work->unkCC[0], 0x55, offset + 0x60, 0, 0);
            func_ov021_0225f6a0(&work->unkCC[1], 0xaa, 0x60 - offset, 0, 1);
            return;
        case 1:
            func_ov021_0225f6a0(&work->unkCC[0], 0x55, offset + 0x60, 0x1e, 0);
            return;
        case -1:
            func_ov021_0225f6a0(&work->unkCC[1], 0xaa, 0x60 - offset, 0x1e, 1);
            return;
        }
        return;
    }
    }
}
