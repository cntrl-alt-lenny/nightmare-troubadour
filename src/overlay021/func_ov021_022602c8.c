#include "game/main_shared.h"
#include "game/ov021_shared.h"
#include "game/shared_scene.h"

typedef struct {
    int x;
    int y;
} Point;

extern int data_02094d74[];

extern int rand(void);
extern void func_ov021_022604c0(int arg0, int arg1);
extern int func_02006590(void);
extern Point func_ov021_02260574(int arg0);

int func_ov021_022602c8(void) {
    Ov021SceneState *work = &data_ov021_022622e0;
    int kind = data_02094d74[gSharedState.player ^ (work->unk58 < 0 ? 1 : 0)];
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
