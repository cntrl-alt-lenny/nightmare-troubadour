#include "game/ov000_object.h"
#include "game/ov011_work.h"

struct SoundEntry;

typedef struct {
    u8 pad0[0x14];
} Ov000Button;

typedef struct {
    int unk0;
    Ov000Object unk4;
    int unke0;
} Owner;

typedef struct {
    Ov000Object unk0;
    u8 paddc[0x2c];
    Ov000Object unk108[4];
    Ov000Object unk478[10];
    Ov000Object unkd10[4];
    Ov000Object unk1080[2];
    Ov000Object unk1238[7];
    Ov000Object unk183c;
    Ov000Button unk1918[4];
    u8 pad1968[0x1c];
    Owner unk1984[3];
    int unk1c30;
} Ov011_02279a78;

typedef struct {
    u8 pad0[0xc00];
    u32 unkc00_0 : 16;
    u32 unkc00_16 : 1;
} Ov011_0227da00;

typedef struct {
    u8 pad0[0x2c];
    int unk2c;
} Struct_02094160;

extern Ov011_02279a78 data_ov011_02279a78;
extern Ov011_0227da00 data_ov011_0227da00;
extern Struct_02094160 gSharedState;

extern void func_ov011_02265468(void);
extern int func_ov000_021bb228(Ov000Object *obj);
extern int func_ov000_021bc9f4(int id);
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern int func_ov011_0225f2c4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);
extern void func_ov000_021bb5d8(Ov000Object *obj, int z);
extern int Ov000_IsFadeOver(void);
extern void func_ov000_021b64ac(Ov000Button *button);
extern void Ov000_DrawButton(Ov000Button *button);
extern char *func_ov000_021b6458(Ov000Button *self);
extern void func_ov000_021b643c(Ov000Button *item);
extern unsigned int func_ov011_02260584(void);
extern u32 func_ov011_0226ac84(void);
extern void func_ov011_0226ac9c(void);
extern int func_ov011_0226052c(void);
extern void func_ov011_0226ad30(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov011_0226059c(void);
extern void func_ov011_0226b1c8(void);
extern void func_ov011_0226b1dc(void);
extern u32 func_ov011_0226bb24(void);
extern int func_ov011_0225f648(void);
extern int func_ov000_021bb0e0(Owner *owner);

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
                    func_ov011_0225f2c4(obj, 0, 0x2d, (j + gSharedState.unk2c / 4) % 3);
                    func_ov000_021bb654(obj, 0x10000, (j * 7 + 0x43) << 12);
                } else {
                    func_ov011_0225f2c4(obj, 0, 0x2e, (j + gSharedState.unk2c / 4) % 3);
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
        Owner *owner = data->unk1984;
        u32 i;

        for (i = 0; i < 3; i++, owner++) {
            func_ov000_021bb0e0(owner);
        }
    }
}
