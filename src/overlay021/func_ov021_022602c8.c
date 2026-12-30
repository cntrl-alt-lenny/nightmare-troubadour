typedef unsigned short u16;

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int step;
    int unk4;
    int unk8;
    char padc[0x48];
    int unk54;
    int unk58;
    char pad5c[4];
    int unk60;
    char pad64[0x18];
    int unk7c;
} Unk_ov021_022622e0;

typedef struct {
    char pad0[0xc10];
    int unkC10;
} SharedState;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

extern Unk_ov021_022622e0 data_ov021_022622e0;
extern int data_02094d74[];
extern SharedState gSharedState;
extern Unk02094c60 data_02094c60;

extern int rand(void);
extern void func_ov021_022604c0(int arg0, int arg1);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern Point func_ov021_02260574(int arg0);

int func_ov021_022602c8(void) {
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;
    int kind = data_02094d74[gSharedState.unkC10 ^ (work->unk58 < 0 ? 1 : 0)];
    int i;

    if (kind == 1) {
        int old;

        work->unk8++;
        old = work->unk54;
        if (work->unk8 < 0x20) {
            work->unk54 = (work->unk8 / 8) & 1;
        } else {
            work->unk54 = rand() % 4 > 0 ? 1 : 0;
        }
        if (work->unk54 != old) {
            func_ov021_022604c0(work->unk54, 0);
        }
        return work->unk8 >= 0x20 ? 1 : 0;
    }
    if (kind == 2) {
        return work->unk60;
    }
    if (Touch_IsHeld() || func_02006590()) {
        int x;
        int y;

        Touch_GetPoint(&x, &y);
        for (i = 0; i < 2; i++) {
            Point pos = func_ov021_02260574(i);

            if (x >= pos.x - 0x44 && x < pos.x + 0x44 && y >= pos.y - 0xc && y < pos.y + 0xb) {
                if (work->unk54 != i) {
                    func_ov021_022604c0(i, 0);
                }
                work->unk54 = i;
                return func_02006590();
            }
        }
        work->unk7c = 1;
        return 0;
    }
    if ((data_02094c60.unk46 & 0xf0) == 0) {
        return data_02094c60.unk44 & 1;
    }
    work->unk54 ^= 1;
    func_ov021_022604c0(work->unk54, 0);
    return 0;
}
