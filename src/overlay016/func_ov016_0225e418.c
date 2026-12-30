#include "game/memory_clear.h"
#include "game/library_objects.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef short s16;
typedef struct GraphicsFile GraphicsFile;
typedef struct SoundEntry SoundEntry;
typedef struct Model Model;
typedef struct { int x, y, z; } Vec3View;
typedef struct { u16 x, y; } Point;
typedef struct { int unk0; } UnkStruct_020138e4;
typedef struct { int unk0, unk4; } UnkStruct_020192dc;
typedef struct { char pad0[0x44]; u16 unk44; } Unk02094c60;
typedef struct { char pad0[0x30]; int unk30; } Struct_02094160;
typedef struct {
    GraphicsFile *file;
    char pad4[4];
    int unk8, unkc;
    s16 paletteOffset;
    char pad12[2];
    u16 unk14 : 4;
    u16 : 12;
    u32 unk18_0 : 7;
    u32 unk18_7 : 7;
    char pad1c[8];
} GraphicsLoadRequest;
typedef struct {
    u32 active : 1, shown : 1, chosen : 1, state : 4;
    char pad4[0x10];
} Ov000Button;
typedef Ov000Button Button;
typedef struct { char pad0[4]; u16 unk4; } AnimData;
typedef struct {
    int frame;
    char pad4[4];
    AnimData *unk8;
} Animation;
typedef struct {
    char pad0[0x10];
    Animation *unk10;
    char pad14[0x40];
} Ov000Obj;
typedef struct {
    Ov000Obj objects[18];
    Model *models[18];
    char pad630[0x124];
    Animation *unk754;
    char pad758[0x64];
    Button buttons[2];
    char pad7e4[0xac];
    int unk890_0 : 8;
    int unk890_8 : 8;
    int unk890_16 : 8;
    int unk890_24 : 4;
    int unk890_28 : 4;
    u8 unk894, unk895;
    char pad896;
    signed char unk897;
    int unk898_0 : 8;
    u32 unk898_8 : 8;
    u32 unk898_16 : 2;
    u32 unk898_18 : 1;
    u32 unk898_19 : 1;
    u32 : 9;
    u32 unk898_29 : 1;
    u32 unk898_30 : 1;
    u32 unk89c;
    GraphicsFile *unk8a0;
} Ov016Work;
typedef struct { signed char unk0, unk1; } Ov016Pair;
typedef struct {
    char pad0[0x1e];
    u8 unk1e;
    char pad1f[0x39];
    const char *unk58[3][6];
    Point unka0[3][6];
    Ov016Pair unke8[4];
    int unkf0;
    char padf4[4];
} Ov016Record;

extern Ov016Work data_ov016_02269080;
extern Ov016Record data_ov016_02262f4c[];
extern const short gSinCosTable[];
extern short data_02063c94[];
extern u16 data_ov016_02262f10[][2];
extern const u16 data_ov016_02262f00[], data_ov016_02262f02[];
extern Vec3View data_ov016_022685d0, data_ov016_022685c4;
extern Unk02094c60 data_02094c60;
extern Struct_02094160 gSharedState;
extern void func_ov000_021b64ac(Button *button);
extern void G3d_ResetDrawingState(void);
extern int func_02013010(void);
extern void func_ov016_022607c0(void);
extern void func_ov016_022606c8(int index);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbFlushP(void);
extern void func_ov000_021b86fc(int arg0);
extern void func_ov000_021b86dc(int arg0);
extern int Ov000_IsFadeOver(void);
extern int func_ov000_021b81e4(void);
extern int func_ov016_02260300(void);
extern void func_0201345c(int arg0);
extern int func_02013968(void);
extern int func_02013834(void);
extern void func_ov016_0226050c(int arg0);
extern void func_ov016_02261afc(void);
extern int func_ov000_021c00ac(void);
extern int func_ov000_021c3fa8(int arg0, int arg1);
extern void func_ov000_021c3e7c(int arg0);
extern void func_020141cc(void);
extern UnkStruct_020138e4 *func_0201312c(void);
extern int func_ov000_021c3748(void);
extern int func_ov000_021c384c(void);
extern UnkStruct_020192dc *func_020192dc(void);
extern void func_ov016_0225f7a0(void);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void func_ov016_0225f46c(int value);
extern void func_ov016_022612f4(int index);
extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern void *GraphicsFile_GetMap(GraphicsFile *file);
extern int func_ov016_022604cc(void);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern int func_ov016_0225f404(int arg0);
extern void *G2_GetBG2CharPtr(void);
extern void *G2_GetBG2ScrPtr(void);
extern void Ov000_HidePlanes(int screen, int planes);
extern void func_ov000_021b7c9c(int screen, int first, int second);
extern void Ov000_UpdateScreens(void);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void func_ov016_0225f9b8(void);
extern void func_ov016_022624f4(int kind, int a, int b, int c);
extern void func_ov016_0225f56c(void);
extern void func_ov016_0225f4a8(void);
extern void func_ov016_0225fdf8(void);
extern void func_ov016_0225fa34(void);
extern void Ov000_FadeOut(int white, int frames);
extern void func_ov000_021c1b48(void);
extern void func_ov000_021bee7c(void);
extern void func_ov000_021c0134(void);
extern void func_ov000_021c3668(void);
extern void Ov000_DrawButton(Ov000Button *button);
extern u32 func_ov000_021b6458(Ov000Button *button);
extern void func_ov000_021b81f4(void);
extern void func_02037754(const Vec3View *src);
extern void func_0203777c(const Vec3View *src);
extern void func_0203a024(G3dRenderObj *obj);
extern void func_0203ac3c(Model *model, u32 index, int value);
extern void SpriteList_Send(int engine);
extern void SpriteList_Clear(int engine);

int func_ov016_0225e418(void)
{
    Ov016Work *w = &data_ov016_02269080;
    Ov016Record *record = &data_ov016_02262f4c[w->unk898_0];
    Animation *anim;
    u32 i;

    if (!w->unk898_19) {
        switch (w->unk895) {
        case 6:
        case 7:
            for (i = 0; i < 2; i++)
                func_ov000_021b64ac(&w->buttons[i]);
            break;
        }
    }
    G3d_ResetDrawingState();
    anim = w->objects[record->unk1e].unk10;
    if (w->unk897 != func_02013010()) {
        w->unk897 = func_02013010();
        func_ov016_022607c0();
        func_ov016_022606c8(w->unk897);
    }
    switch (w->unk897) {
    case 0:
    case 1:
    case 2:
        anim->frame = w->unk897 << 12;
        break;
    case 3:
        anim->frame = (anim->unk8->unk4 << 12) - 1;
        break;
    }
    if (w->unk898_0 != 2 && w->unk898_0 != 3) {
        int t;
        s16 scale = (data_02063c94[1] * 4095) >> 12;
        int ratio;
        u16 *p;
        int angle;
        s16 lx, lz;
        t = 256 - w->unk898_8;
        if (t > 60)
            t = 60;
        ratio = (t << 8) / 60;
        p = data_ov016_02262f10[w->unk897];
        if (w->unk898_8)
            w->unk898_8--;
        angle = (u16)(p[0] + (p[1] - p[0]) * ratio / 256);
        lx = (s16)((gSinCosTable[((u16)angle >> 4) * 2 + 1] * scale) >> 12);
        lz = (s16)((gSinCosTable[((u16)angle >> 4) * 2] * scale) >> 12);
        NNS_G3dGlbLightVector(3, lx, (s16)-data_02063c94[0], lz);
        NNS_G3dGlbFlushP();
    }
    if (w->unk898_0 == 0) {
        anim = w->objects[14].unk10;
        switch (w->unk898_16) {
        case 1:
            if (anim->frame < (anim->unk8->unk4 << 12))
                anim->frame += 4096;
            break;
        case 2:
            if (anim->frame)
                anim->frame -= 4096;
            break;
        }
    }
    switch (w->unk895) {
    case 0:
        if (w->unk890_0 != -1) {
            func_ov000_021b86fc(4);
            func_ov000_021b86dc(1);
        }
        w->unk895++;
    case 1:
        if (Ov000_IsFadeOver() && !func_ov000_021b81e4())
            w->unk895++;
        break;
    case 2:
        func_0201345c(func_ov016_02260300());
        if (func_02013968() || func_02013834() || w->unk898_30) {
            w->unk895++;
        } else {
            func_ov016_0226050c(1);
            w->unk895 += 3;
            func_ov016_02261afc();
        }
        break;
    case 3:
        if (!func_ov000_021c00ac()) {
            if (w->unk898_30) {
                w->unk898_30 = 0;
                if (w->unk898_0 == 1)
                    func_ov000_021c3e7c(func_ov000_021c3fa8(1, 15));
                else
                    func_ov000_021c3e7c(func_ov000_021c3fa8(1, 16));
            } else {
                func_020141cc();
                func_ov000_021c3e7c(func_0201312c()->unk0);
            }
            w->unk895++;
        }
        break;
    case 4:
        if (func_ov000_021c3748()) {
            func_0201345c(func_ov016_02260300());
            if (func_ov000_021c384c() || func_020192dc()->unk4) {
                func_ov016_0225f7a0();
                w->unk895 = 11;
                break;
            }
            if (func_02013968() || func_02013834()) {
                w->unk895--;
                break;
            }
            func_ov016_0226050c(1);
            Ov000_ShowPlanes(1, 4);
            func_ov016_0225f46c(1);
            func_ov016_02261afc();
            switch (w->unk898_0) {
            case 2:
            case 3:
                if (!w->unk890_24 && !w->unk890_0)
                    w->unk890_0 = 1;
                break;
            }
            func_ov016_022612f4(w->unk890_24 ? w->unk890_16 : w->unk890_0);
            w->unk890_8 = -1;
            w->unk895++;
        } else {
            func_ov016_0225f46c(0);
        }
        break;
    case 5:
        if (!func_ov000_021c00ac()) {
            switch (w->unk898_0) {
            case 2:
            case 3:
                if (!w->unk890_0)
                    w->unk890_0 = -1;
                break;
            }
            w->unk895++;
        }
        break;
    case 6: {
        int x = 0, y = 0;
        int index = w->unk890_24 ? w->unk890_16 : w->unk890_0;
        Ov016Record *menu = &data_ov016_02262f4c[w->unk898_0];

        if (Touch_IsHeld() || func_02006590()) {
            u8 *map;
            Touch_GetPoint(&x, &y);
            map = GraphicsFile_GetMap(w->unk8a0);
            index = (map + y * 256)[x];
        } else if (data_02094c60.unk44 & 0x50) {
            index++;
            index %= func_ov016_022604cc();
            switch (w->unk898_0) {
            case 2:
            case 3:
                if (!w->unk890_24 && !index)
                    index = 1;
                break;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk44 & 0xa0) {
            if (--index < 0)
                index = func_ov016_022604cc() - 1;
            switch (w->unk898_0) {
            case 2:
            case 3:
                if (!w->unk890_24 && !index)
                    index = func_ov016_022604cc() - 1;
                break;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        index = func_ov016_0225f404(index);
        if (w->unk890_24)
            w->unk890_16 = index;
        else
            w->unk890_0 = index;
        if (index != w->unk890_8) {
            w->unk890_8 = index;
            w->unk898_29 = 1;
            if (index < func_ov016_022604cc() && index >= 0) {
                int col = w->unk890_24 ? w->unk890_16 : w->unk890_0;
                int row = w->unk890_24 ? w->unk890_0 : 0;
                const char *name = menu->unk58[row][col];
                GraphicsLoadRequest load;
                Point *points;
                int dx, dy;

                *(volatile u16 *)0x400000c = (*(volatile u16 *)0x400000c & 0x43) | 0x700;
                MI_CpuClearFast(G2_GetBG2CharPtr(), 0x20);
                MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);
                Ov000_HidePlanes(0, 4);
                func_ov000_021b7c9c(0, 63, 63);
                Ov000_UpdateScreens();
                *(volatile u16 *)0x4000008 = (*(volatile u16 *)0x4000008 & ~3) | 3;
                *(volatile u16 *)0x400000a &= ~3;
                *(volatile u16 *)0x400000c = (*(volatile u16 *)0x400000c & ~3) | 1;
                func_0201bafc(&load);
                load.file = func_02006d98(name, 4);
                load.unk18_0 = 0;
                load.unk18_7 = 0;
                load.unk8 = 0;
                load.paletteOffset = 0;
                load.unkc = 0x120;
                load.unk14 = 2;
                GraphicsLoad_Run(&load);
                func_02006d70(load.file);
                Ov000_ShowPlanes(0, 4);
                Ov000_UpdateScreens();
                points = &menu->unka0[w->unk890_24][index];
                dx = -points->x;
                dy = -points->y;
                *(volatile u32 *)0x4000018 = (dx & 0x1ff) | (((u32)dy << 16) & 0x1ff0000);
                func_ov016_022612f4(index);
            } else {
                MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);
                w->unk898_29 = 0;
            }
        }
        if (func_02006590() || (data_02094c60.unk44 & 1)) {
            if ((func_02006590() || w->unk898_29) && index >= 0 && index < func_ov016_022604cc()) {
                func_ov016_0225f9b8();
                Sound_PlayEffect(0x3a, -1, 0, 1);
            } else if (!func_02006590()) {
                if (index < 0 || index >= func_ov016_022604cc()) {
                    switch (w->unk898_0) {
                    case 2:
                    case 3:
                        if (w->unk890_24)
                            w->unk890_16 = 0;
                        else
                            w->unk890_0 = 1;
                        break;
                    default:
                        w->unk890_0 = 0;
                    }
                }
                w->unk890_8 = -10;
            }
        } else if ((data_02094c60.unk44 & 0x800) && !w->unk898_19) {
            w->unk895 = 7;
            Sound_PlayEffect(0x3a, -1, 0, 1);
        }
        break;
    }
    case 7:
        if (Touch_IsHeld() || func_02006590()) {
            w->unk895 = 6;
        } else {
            if (data_02094c60.unk44 & 0x30) {
                w->unk894 ^= 1;
                Sound_PlayEffect(0x4c, -1, 0, 1);
            } else if (data_02094c60.unk44 & 1) {
                w->buttons[w->unk894].chosen = 1;
            } else if (data_02094c60.unk44 & 2) {
                w->unk895 = 6;
                Sound_PlayEffect(0x46, -1, 0, 1);
            }
            w->buttons[w->unk894].state = 1;
        }
        func_ov016_022624f4(2, data_ov016_02262f00[w->unk894 * 2] + 14,
                           data_ov016_02262f02[w->unk894 * 2], 0);
        break;
    case 8:
        if (!func_ov000_021b81e4())
            w->unk895++;
        break;
    case 9: {
        Ov016Record *menu = &data_ov016_02262f4c[w->unk898_0];
        w->unk754 = 0;
        for (i = 0; menu->unke8[i].unk0 != -1; i++) {
            if (w->unk890_0 == menu->unke8[i].unk0)
                w->unk754 = w->objects[menu->unke8[i].unk1].unk10;
        }
        switch (w->unk898_0) {
        case 0:
            switch (w->unk890_0) {
            case 0:
                Sound_PlayEffect(0x59, -1, 0, 1);
                break;
            case 2:
                Sound_PlayEffect(0x58, -1, 0, 1);
                break;
            }
            w->unk898_18 = 1;
            break;
        case 1:
            if (!w->unk890_0)
                Sound_PlayEffect(0x5a, -1, 0, 1);
            break;
        }
        w->unk895++;
        break;
    }
    case 10:
        anim = w->unk754;
        if (anim && anim->frame < (anim->unk8->unk4 << 12)) {
            anim->frame += 4096;
            break;
        }
        switch (w->unk898_0) {
        case 0: func_ov016_0225f56c(); break;
        case 1: func_ov016_0225f4a8(); break;
        case 2: func_ov016_0225fdf8(); break;
        case 3: func_ov016_0225fa34(); break;
        }
        w->unk895++;
        break;
    case 11:
        Ov000_FadeOut(0, 16);
        w->unk895++;
        break;
    case 12:
        if (Ov000_IsFadeOver())
            return 1;
        break;
    case 13:
        anim = w->unk754;
        if (anim && anim->frame > 0) {
            anim->frame -= 4096;
            break;
        }
        func_ov000_021b86fc(4);
        func_ov000_021b86dc(1);
        if (!w->unk898_0) {
            w->unk898_18 = 0;
            if (w->unk890_0 == 2 || w->unk890_0 == 0)
                Sound_PlayEffect(0x57, -1, 0, 1);
        }
        w->unk895++;
        break;
    case 14:
        if (!func_ov000_021b81e4()) {
            func_0201345c(func_ov016_02260300());
            if (func_02013968() || func_02013834()) {
                w->unk895 = 3;
            } else {
                w->unk895 = 6;
                func_ov016_0226050c(1);
            }
        }
        break;
    }
    if (w->unk895 != 1 && w->unk895 != 12) {
        func_ov000_021c1b48();
        func_ov000_021bee7c();
        func_ov000_021c0134();
        func_ov000_021c3668();
    }
    if (!w->unk898_19) {
        for (u32 i = 0; i < 2; i++)
            Ov000_DrawButton(&w->buttons[i]);
        if (w->unk895 == 6 || w->unk895 == 7) {
            if (func_ov000_021b6458(&w->buttons[1])) {
                gSharedState.unk30 = 10;
                w->unk895 = 11;
                Sound_PlayEffect(0x3a, -1, 0, 1);
            } else if (func_ov000_021b6458(&w->buttons[0])) {
                gSharedState.unk30 = 11;
                w->unk895 = 11;
                Sound_PlayEffect(0x3a, -1, 0, 1);
            }
        }
    }
    func_ov000_021b81f4();
    for (u32 i = 0; i < w->unk89c - 1; i++) {
        Vec3View a = data_ov016_022685d0;
        Vec3View b = {0, 0, 0};
        int skip = 0;

        func_02037754(&a);
        func_0203777c(&b);
        if (!w->unk898_0) {
            switch (i) {
            case 8:
                skip = 1;
                break;
            case 15:
                if (!w->unk898_18)
                    skip = 1;
                break;
            }
        }
        if (!skip) {
            NNS_G3dGlbFlushP();
            func_0203a024((G3dRenderObj *)&w->objects[i]);
        }
    }
    if (w->unk898_0 != 2 && w->unk898_0 != 3) {
        Vec3View a = data_ov016_022685c4;
        Vec3View b = {0, 0, 0};
        int value;

        func_02037754(&a);
        func_0203777c(&b);
        value = 0;
        if (w->unk897 == 3)
            value = 31;
        func_0203ac3c(w->models[record->unk1e], 0, value);
        NNS_G3dGlbFlushP();
        func_0203a024((G3dRenderObj *)&w->objects[record->unk1e]);
    }
    *(volatile u32 *)0x4000540 = 2;
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    Ov000_UpdateScreens();
    return 0;
}
