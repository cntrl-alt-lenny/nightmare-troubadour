#include "game/ov000_object.h"
#include "game/ov011_work.h"
#include "game/shared_scene.h"
#include "game/ov000_core.h"
#include "game/scene2d.h"
#include "game/ov011_shared.h"
#include "game/ov000_shared.h"

struct SoundEntry;

extern void func_ov011_02265468(void);
extern int func_ov000_021bb228(Ov000Object *obj);
extern int func_ov000_021bc9f4(int id);
extern int func_ov011_0225f2c4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);
extern int Ov000_IsFadeOver(void);
extern void Ov000_DrawButton(Ov000Button *button);
extern unsigned int func_ov011_02260584(void);
extern u32 func_ov011_0226ac84(void);
extern void func_ov011_0226ac9c(void);
extern int func_ov011_0226052c(void);
extern void func_ov011_0226ad30(void);
extern int func_ov011_0226059c(void);
extern void func_ov011_0226b1c8(void);
extern void func_ov011_0226b1dc(void);
extern u32 func_ov011_0226bb24(void);
extern int func_ov011_0225f648(void);

static inline void DrawObjects(Ov000Object *objs, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++) {
        func_ov000_021bb228(&objs[i]);
    }
}

void func_ov011_02264f34(void)
{
    Ov011_02279a78 *data = &data_ov011_02279a78;
    Ov000Button *button;

    func_ov011_02265468();
    func_ov000_021bb228(&data->unk0);
    DrawObjects(data->unk108, 4);
    DrawObjects(data->unk478, 10);
    if (data_ov011_0226c2e4.unkd40 == 1) {
        int j;
        Ov000Object *obj = &data->unkd10[2];
        int diff = func_ov000_021bc9f4(2) - data_ov011_0226c2e4.unkd3c;

        for (j = 0; j < 2; obj++, j++) {
            if (diff == 0) {
                func_ov000_021bb6b4(obj, 0);
            } else {
                if (diff > 0) {
                    func_ov011_0225f2c4(obj, 0, 0x2d, (j + gSharedState.frame / 4) % 3);
                    func_ov000_021bb654(obj, 0x10000, (j * 7 + 0x43) << 12);
                } else {
                    func_ov011_0225f2c4(obj, 0, 0x2e, (j + gSharedState.frame / 4) % 3);
                    func_ov000_021bb654(obj, 0x10000, (j * 7 + 0x5c) << 12);
                }
                func_ov000_021bb6b4(obj, 1);
            }
        }
        {
            Ov000Object *obj = data->unkd10;
            u32 i;

            for (i = 0; i < 4; i++, obj++) {
                func_ov000_021bb5d8(obj, data->unk1c30);
                func_ov000_021bb228(obj);
            }
        }
    }
    if (data_ov011_0226c2e4.unkd40 == 2) {
        DrawObjects(data->unkd10, 4);
    }
    DrawObjects(data->unk1080, 2);
    DrawObjects(data->unk1238, 7);
    {
        u32 i;
        Ov000Button *button = data->unk1918;

        for (i = 0; i < 4; i++, button++) {
            if (i != 2 || data_ov011_0226c2e4.unkd40 == 0) {
                if (Ov000_IsFadeOver()) {
                    func_ov000_021b64ac(button);
                }
                Ov000_DrawButton(button);
            }
        }
    }

    button = &data->unk1918[0];
    if (func_ov000_021b6458(button) && func_ov011_02260584() != 1 && func_ov011_02260584() != 3) {
        if (func_ov011_0226ac84()) {
            func_ov011_0226ac9c();
        } else if (func_ov011_0226052c() && !data_ov011_0227da00.unkc00_16) {
            func_ov011_0226ad30();
        }
        Sound_PlayEffect(0x3a, -1, 0, 1);
    }
    func_ov000_021b643c(button);

    button = &data->unk1918[1];
    if (!func_ov011_0226ac84() && func_ov011_0226052c() && !data_ov011_0227da00.unkc00_16) {
        if (func_ov000_021b6458(button)) {
            if (func_ov011_0226059c()) {
                Sound_PlayEffect(0x3a, -1, 0, 1);
            } else {
                Sound_PlayEffect(0x46, -1, 0, 1);
            }
            func_ov000_021b643c(button);
        }
    } else {
        func_ov000_021b643c(button);
    }

    button = &data->unk1918[2];
    if (func_ov011_0226052c() && !func_ov011_0226ac84()) {
        if (func_ov000_021b6458(button)) {
            if (data_ov011_0227da00.unkc00_16) {
                func_ov011_0226b1c8();
            } else {
                func_ov011_0226b1dc();
            }
            func_ov000_021b643c(button);
            Sound_PlayEffect(0x3a, -1, 0, 1);
        }
    } else {
        func_ov000_021b643c(button);
    }

    button = &data->unk1918[3];
    if (func_ov011_0226052c()) {
        if (func_ov000_021b6458(button) && !func_ov011_0226bb24()) {
            if (func_ov011_0225f648()) {
                Sound_PlayEffect(0x42, -1, 0, 1);
            } else {
                func_ov000_021b643c(button);
                Sound_PlayEffect(0x46, -1, 0, 1);
            }
        }
    } else {
        func_ov000_021b643c(button);
    }

    {
        Ov000_021bb0d0 *owner = data->unk1984;
        u32 i;

        for (i = 0; i < 3; i++, owner++) {
            func_ov000_021bb0e0(owner);
        }
    }
}
