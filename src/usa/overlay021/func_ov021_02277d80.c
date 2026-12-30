#include "../game/main_shared.h"
#include "../game/ov021_shared.h"
#include "../game/shared_scene.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

typedef struct {
    int x;
    int y;
} Point;

struct SoundEntry;
extern int data_020934b4[];

extern BOOL Wireless_IsParent(void);
extern u32 func_020064b8(void);
extern Point func_ov021_02277f60(int arg0);

int func_ov021_02277d80(void) {
    Ov021SceneState *work = &data_ov021_022792e0;

    if (data_020934b4[gSharedState.player] == 1) {
        work->unk4c[0] = Wireless_IsParent() ? 0 : 1;
        return 1;
    }
    if (Touch_IsHeld() || func_020064b8()) {
        Point touch;
        int i;

        Touch_GetPoint(&touch.x, &touch.y);
        for (i = 4; i < 7; i++) {
            Point pos = func_ov021_02277f60(i);
            int dy = pos.y - touch.y;
            int dx = pos.x - touch.x;

            if (dx * dx + dy * dy <= 0x17c) {
                int index = (i - 2) % 3;

                if (work->unk4c[0] != index) {
                    func_0202d568(0x38, -1, 0, 3);
                }
                work->unk4c[0] = index;
                return func_020064b8();
            }
        }
        work->unk7c = 1;
        return 0;
    }
    if (data_020933a0.unk46 & 0x10) {
        work->unk4c[0] = (work->unk4c[0] + 1) % 3;
        func_0202d568(0x38, -1, 0, 3);
    } else if (data_020933a0.unk46 & 0x20) {
        work->unk4c[0] = (work->unk4c[0] + 2) % 3;
        func_0202d568(0x38, -1, 0, 3);
    }
    return data_020933a0.unk44 & 1;
}
