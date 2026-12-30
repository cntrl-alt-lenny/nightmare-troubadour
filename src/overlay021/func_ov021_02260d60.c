#include "game/main_shared.h"
#include "game/ov021_shared.h"
#include "game/shared_scene.h"

typedef struct {
    int x;
    int y;
} Point;

struct SoundEntry;
extern int data_02094d74[];

extern BOOL Wireless_IsParent(void);
extern u32 func_02006590(void);
extern Point func_ov021_02260f40(int arg0);

int func_ov021_02260d60(void) {
    Ov021SceneState *work = &data_ov021_022622e0;

    if (data_02094d74[gSharedState.player] == 1) {
        work->unk4c[0] = Wireless_IsParent() ? 0 : 1;
        return 1;
    }
    if (Touch_IsHeld() || func_02006590()) {
        Point touch;
        int i;

        Touch_GetPoint(&touch.x, &touch.y);
        for (i = 4; i < 7; i++) {
            Point pos = func_ov021_02260f40(i);
            int dy = pos.y - touch.y;
            int dx = pos.x - touch.x;

            if (dx * dx + dy * dy <= 0x17c) {
                int index = (i - 2) % 3;

                if (work->unk4c[0] != index) {
                    Sound_PlayEffect(0x38, -1, 0, 3);
                }
                work->unk4c[0] = index;
                return func_02006590();
            }
        }
        work->unk7c = 1;
        return 0;
    }
    if (data_02094c60.unk46 & 0x10) {
        work->unk4c[0] = (work->unk4c[0] + 1) % 3;
        Sound_PlayEffect(0x38, -1, 0, 3);
    } else if (data_02094c60.unk46 & 0x20) {
        work->unk4c[0] = (work->unk4c[0] + 2) % 3;
        Sound_PlayEffect(0x38, -1, 0, 3);
    }
    return data_02094c60.unk44 & 1;
}
