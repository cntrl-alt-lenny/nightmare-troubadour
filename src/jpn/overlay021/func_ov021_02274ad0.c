#include "../game/ov021_shared.h"
#include "../game/scene2d.h"

typedef volatile unsigned int vu32View;

static inline u32 GetVisiblePlane(void) {
    return (REG_DB_DISPCNT & 0x1f00) >> 8;
}

static inline void SetVisiblePlane(u32 plane) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (plane << 8);
}

void func_ov021_02274ad0(void) {
    Ov021SceneState *work = &data_ov021_02277100;

    switch (work->unk4) {
    case 0x12:
        if (work->unk58 < 0) {
            return;
        }
    case 7:
        REG_DB_BG2OFS = work->unk98++ & 0xff;
        SetVisiblePlane(GetVisiblePlane() | 4);
        return;
    case 0x16:
        return;
    default:
        SetVisiblePlane(GetVisiblePlane() & ~4);
        return;
    }
}
