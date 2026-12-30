#include "game/ov000_core.h"
#include "game/ov015_entry.h"
#include "game/ov015_shared.h"
#include "game/shared_scene.h"
#include "nitro/vec.h"

struct SoundEntry;

extern Ov000Button data_ov015_0226b3a8;
extern Ov015Work data_ov015_0226a4a8;
extern int func_ov000_021b6458(Ov000Button *self);
extern int func_02006498(void);
extern int VEC_Distance(Vec3 *a, Vec3 *b);
extern void func_ov015_0226171c(int value);
extern void func_ov000_021b643c(Ov000Button *item);
extern Ov015Entry *func_ov015_022647a0(Ov015Entry *entries, int count);

static inline void Vec3_Set(Vec3 *vec, int x, int y, int z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void func_ov015_0226005c(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int pressed = func_ov000_021b6458(&data_ov015_0226b3a8);

    if (!pressed && work->unkF00.active && func_02006498()) {
        int x;
        int y;
        Vec3 point;
        Vec3 target;

        Touch_GetPoint(&x, &y);
        Vec3_Set(&point, work->unk1448 + (x << 12), work->unk144C + (y << 12), 0);
        Vec3_Set(&target, work->unk1450, work->unk1454, 0);
        if (VEC_Distance(&point, &target) < 0x20000) {
            pressed = 1;
        }
    }
    if (pressed) {
        func_ov015_0226171c(3);
        func_ov000_021b643c(&work->unkF00);
        work->unk14D5 = func_ov015_022647a0(work->unkF7C, work->unk1490)->pad22[1];
        Sound_PlayEffect(0x3a, -1, 0, 1);
    }
    if (func_ov000_021b6458(&work->unkEB0)) {
        func_ov000_021b643c(&work->unkF00);
        work->unk148C_9 = 6;
        gSharedState.extraFrames = -1;
        gSharedState.version = 0x32;
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    if (func_ov000_021b6458(&work->unkEC4)) {
        func_ov000_021b643c(&work->unkF14);
        work->unk148C_9 = 6;
        gSharedState.extraFrames = -1;
        gSharedState.version = 0x33;
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    if (func_ov000_021b6458(&work->unkED8)) {
        func_ov000_021b643c(&work->unkF28);
        work->unk148C_9 = 6;
        gSharedState.extraFrames = -1;
        gSharedState.version = 0x34;
        Sound_PlayEffect(0x3a, -1, 0, 1);
    }
}
