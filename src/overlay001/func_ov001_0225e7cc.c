#include "game/main_shared.h"
#include "game/ov000_core.h"
#include "game/ov000_curve.h"
#include "game/ov000_object.h"
#include "game/deck_cards.h"
#include "game/named_deck.h"
#include "game/sprite_cell.h"

typedef Ov000Button Button;
typedef Ov000Curve Ov000Flags;
typedef struct SoundEntry SoundEntry;
typedef int (*SceneStep)(void);
typedef Main_02096fa8 Struct_02096fa8;

typedef struct CellAnimation {
    u8 pad0[0x2c];
    SpriteCell *cell;
} CellAnimation;

typedef struct {
    char unk0;
    char unk1[0x17];
    DeckCards unk18;
} UnkOv022Entry;

typedef struct Ov001DeckSlot {
    union {
        char unk0;
        struct {
            u32 : 8;
            u32 unk0_8 : 1;
            u32 unk0_9 : 1;
            u32 unk0_10 : 8;
        };
    };
    UnkOv022Entry unk4;
} Ov001DeckSlot;

typedef struct Ov001CardPicture {
    Ov000Object unk0;
    u8 paddc[0xc];
} Ov001CardPicture;

typedef struct Ov001_022631e8 {
    int unk0;
    int *unk4;
    int unk8;
    int unkc;
    u8 pad10[0x28];
    union {
        CellAnimation *unk38[16];
        struct {
            u8 pad38[0x28];
            CellAnimation *unk60[6];
        };
    };
    u8 pad78[8];
    Ov000Button unk80[6];
    u8 padf8[0x90];
    Ov000Curve unk188;
    Ov001DeckSlot unk19C[2][30];
    int unk3e8c;
    int unk3e90;
    int unk3e94;
    u8 pad3e98[0xb8];
    Ov001CardPicture unk3f50[0x6e];
    u8 pada300[0x3c];
    int unka33c;
    u8 pada340[0x1c];
    u8 unka35c[2];
    u8 pada35e[0xa];
    int unka368;
    int unka36c;
    int unka370;
    int unka374;
    int unka378;
    u8 pada37c[4];
    int unka380;
    int unka384;
    u8 pada388[0x1afc];
    u32 unkbe84;
    u8 padbe88[8];
    u32 unkbe90;
    u8 padbe94[4];
    u32 unkbe98;
} UnkOv001;

typedef struct Ov001_0226d1e8 {
    u8 pad0[0x374];
    int unk374;
} UnkOv001Sub;

typedef struct {
    u16 x, y;
} Point;

typedef struct {
    Point unk0[2];
} PointTable;

typedef struct {
    int pos[2];
} Position;

extern UnkOv001Sub data_ov001_0226d1e8;
extern UnkOv001 data_ov001_022631e8;
extern PointTable data_ov001_02262d7c;
extern Point data_ov001_02262d64;
extern Position data_ov001_02262d74;
extern Struct_02096fa8 gSave;

extern void func_ov000_021b64ac(Button *button);
extern u32 func_ov000_021b6458(Ov000Button *button);
extern void func_ov000_021b643c(Ov000Button *button);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern char *GameText_Get(int id);
extern void func_ov001_02262ab0(char *string);
extern u32 Touch_IsHeld(void);
extern void func_ov001_02260618(void);
extern void func_02012060(int player, UnkOv022Entry *destination);
extern int Recipe_Save(int group, int slot, const NamedDeck *recipe);
extern int func_02012118(const DeckCards *deck);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void func_ov001_02261b90(void);
extern void func_ov001_0226179c(int force);
extern void func_ov001_0225f7fc(void);
extern void func_ov001_02260918(void);
extern void func_ov000_021b671c(Ov000Curve *bar);
extern u32 func_ov000_021b6cbc(Ov000Curve *bar);
extern u32 func_ov000_021b6bf8(Ov000Flags *flags);
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern Sprite *func_0201c010(int engine, const SpriteCell *cell, const int *position, u16 affine,
    int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset,
    int paletteOffset, int mode, int mosaic);
extern void func_ov001_0225fe48(void *arg0, CellAnimation *sprite, int firstFrame, int value,
    int x, unsigned int y, int width, int digits, int showZeros, int arg9, int arg10);
extern u32 func_ov000_021b6bc8(Ov000Curve *bar);
extern void func_ov001_02262544(void);
extern int func_ov001_02260828(int allowHeld);
extern BOOL Wireless_HasActivity(void);
extern int Wireless_GetLinkLevel(void);
extern Sprite *func_020060f0(int engine, int order);
extern void MIi_CpuCopy16(const void *src, void *dst, int size);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern void func_ov001_0225f954(void);
extern int Recipe_Delete(int group, int slot);
extern void SpriteList_Send(int engine);
extern void SpriteList_Clear(int engine);
extern void func_ov001_0226003c(void);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G3d_ResetDrawingState(void);
extern void func_ov000_021b81f4(void);
extern void func_ov001_022613e8(int *a, int b, int c);
extern int func_ov000_021bb228(Ov000Object *obj);
extern int func_ov000_021bb1ec(Ov000Object *obj);
extern int func_ov001_02260174(void);
extern int func_020091c8(void);
extern void Scene_SetFunction(SceneStep scene);
extern int func_0201e4f8(void);

int func_ov001_0225e7cc(void) {
    UnkOv001 *work = &data_ov001_022631e8;
    int step = data_ov001_0226d1e8.unk374++;

    switch (step) {
    case 0:
        if (Ov000_IsFadeOver()) {
            step++;
        }
        break;
    case 1:
        if (work->unk3e8c != 0) {
            break;
        }
        for (u32 i = 0; i < 6; i++) {
            func_ov000_021b64ac(&work->unk80[i]);
        }
        if (func_ov000_021b6458(&work->unk80[4])) {
            Ov001DeckSlot *slot = &work->unk19C[work->unka370 - 1][work->unkbe84];

            func_ov000_021b643c(&work->unk80[4]);
            if (work->unka370 - 1 == 1 || slot->unk0 < 0) {
                Sound_PlayEffect(0x46, -1, 0, 1);
            } else {
                Sound_PlayEffect(0x3a, -1, 0, 1);
                func_ov001_02262ab0(GameText_Get(0x163));
            }
            break;
        }
        if (func_ov000_021b6458(&work->unk80[3])) {
            Ov001DeckSlot *slot = &work->unk19C[work->unka370 - 1][work->unkbe84];

            func_ov000_021b643c(&work->unk80[3]);
            if (work->unka370 - 1 == 1 || slot->unk0 < 0) {
                Sound_PlayEffect(0x46, -1, 0, 1);
            } else {
                Ov000_FadeOut(0, 16);
                Sound_PlayEffect(0x3a, -1, 0, 1);
                work->unka380 = 1;
                step = 9;
            }
            break;
        }
        if (func_ov000_021b6458(&work->unk80[0]) || (data_02094c60.unk44 & 2)) {
            Ov000_FadeOut(0, 16);
            Sound_PlayEffect(0x42, -1, 0, 1);
            step = 9;
            break;
        }
        if (work->unk0 && (func_ov000_021b6458(&work->unk80[5]) || (data_02094c60.unk44 & 1))) {
            Ov001DeckSlot *slot = &work->unk19C[work->unka370 - 1][work->unkbe84];
            int valid = 1;

            if (work->unk0 == 2) {
                if (!slot->unk0_10 || slot->unk0 < 0) {
                    valid = 0;
                }
            } else if (work->unk0 == 3) {
                if (slot->unk0 < 0) {
                    valid = 0;
                }
            } else if (slot->unk0 >= 0) {
                func_ov000_021b643c(&work->unk80[5]);
                Sound_PlayEffect(0x3a, -1, 0, 1);
                func_ov001_02262ab0(GameText_Get(0x164));
                break;
            }
            if (valid) {
                Sound_PlayEffect(0x3a, -1, 0, 1);
                step = 5;
            } else {
                func_ov000_021b643c(&work->unk80[5]);
                Sound_PlayEffect(0x46, -1, 0, 1);
            }
            break;
        }
        if (!Touch_IsHeld()) {
            func_ov001_02260618();
            if ((data_02094c60.unk44 & 0x800) || (!work->unk0 && (data_02094c60.unk44 & 1))) {
                work->unka378 = 0;
                step++;
                Sound_PlayEffect(0x3a, -1, 0, 1);
            }
        }
        break;
    case 2:
        if (work->unk3e8c != 0) {
            break;
        }
        Ov000Button *button = work->unk80;
        for (u32 i = 0; i < 6; i++) {
            func_ov000_021b64ac(button++);
        }
        if (data_02094c60.unk44 & 0x10) {
            work->unka378 = (work->unka378 + 1) % work->unk8;
            work->unk80[work->unk4[work->unka378]].active = 1;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk44 & 0x20) {
            work->unka378 = (work->unka378 - 1 + work->unk8) % work->unk8;
            work->unk80[work->unk4[work->unka378]].active = 1;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk44 & 1) {
            work->unk80[work->unk4[work->unka378]].chosen = 1;
            work->unka378 = -1;
            step--;
        } else if (data_02094c60.unk44 & 2) {
            work->unka378 = -1;
            step--;
            Sound_PlayEffect(0x46, -1, 0, 1);
        } else if (Touch_IsHeld()) {
            work->unka378 = -1;
            step--;
        }
        break;
    case 5:
        if (work->unk0 == 1 || work->unk0 == 4) {
            Ov001DeckSlot *slot = &work->unk19C[work->unka370 - 1][work->unkbe84];
            UnkOv022Entry recipe;

            func_02012060(0, &recipe);
            if (Recipe_Save(work->unka370 - 1, work->unkbe84, (const NamedDeck *)&recipe)) {
                slot->unk0_10 = func_02012118(&recipe.unk18);
                slot->unk0 = work->unkbe84;
                slot->unk0_8 = recipe.unk18.sideCount != 0;
                slot->unk0_9 = work->unka370 - 1;
                Copy32(&recipe, &slot->unk4, sizeof(recipe));
                func_ov001_02261b90();
                func_ov001_0226179c(1);
                work->unkc = 1;
                work->unka384 = 0x60;
                step++;
            } else {
                func_ov001_02262ab0(GameText_Get(0x167));
                step = 1;
            }
        } else {
            work->unkc = 1;
            work->unka384 = 0x60;
            step++;
        }
        break;
    case 6:
        if (work->unka384 == 0) {
            Ov000_FadeOut(0, 16);
            step = 9;
        }
        break;
    case 9:
        if (Ov000_IsFadeOver()) {
            return 1;
        }
        break;
    }
    work->unka374 = (u8)step;
    if ((work->unk0 == 0 || work->unk0 == 2) && (u32)(work->unka374 - 1) <= 1) {
        func_ov001_0225f7fc();
    }
    func_ov001_02260918();
    for (u32 i = 0; i < 6; i++) {
        Ov000_DrawButton(&work->unk80[i]);
    }
    Ov000Curve *bar = &work->unk188;
    if (!work->unk3e8c) {
        func_ov000_021b671c(bar);
    }
    if (work->unkbe98 > 6) {
        CellAnimation *sprite = work->unk38[0];
        int pos[2];
        int frame = 1;

        pos[0] = 0xf0000;
        pos[1] = func_ov000_021b6cbc(bar) << 12;
        if (func_ov000_021b6bf8(bar) == 1) {
            frame = 3;
        }
        G2d_ApplyCellFrame(sprite, (u16)frame);
        func_0201c010(2, sprite->cell, pos, 0, 0, 0, 0, 1, 0, 0, 0, 0);
    }
    if (work->unk0 == 0) {
        int group = work->unka370 - 1;
        CellAnimation *sprite = work->unk38[0];
        int pos[2];

        pos[0] = (group * 30 + 6) << 12;
        pos[1] = 0xa5000;
        G2d_ApplyCellFrame(sprite, (u16)(group + 10));
        func_0201c010(2, sprite->cell, pos, 0, 0, 0, 0, 1, 0, 0, 0, 0);

        PointTable table = data_ov001_02262d7c;
        for (u32 i = 0; i < 2; i++) {
            func_ov001_0225fe48((void *)2, work->unk38[0], 14, work->unka35c[i],
                table.unk0[i].x << 12, table.unk0[i].y << 12, 4, 2, 0, 0, 0);
        }

        int language = gSave.language;
        if (language) {
            CellAnimation *sprite = work->unk60[language];
            int pos[2];

            G2d_ApplyCellFrame(sprite, 0);
            pos[0] = 0;
            pos[1] = -0x2000;
            func_0201c010(2, sprite->cell, pos, 0, 0, 0, 0, 0, 0x18400, 0xa00, 0, 0);
        }
    }
    {
        Point origin = data_ov001_02262d64;

        for (int i = 0; i < 6; i++) {
            CellAnimation *sprite = work->unk38[0];
            Ov001DeckSlot *slot = &work->unk19C[work->unka370 - 1][i + func_ov000_021b6bc8(&work->unk188)];
            int value = slot->unk0_10;

            if (slot->unk0 < 0) {
                value = 0;
            }
            func_ov001_0225fe48((void *)2, sprite, 26, value, origin.x << 12, (origin.y + i * 20) << 12, 5, 3, 0, 0, 0);
        }
    }
    if (work->unk0 == 0 || work->unk0 == 2) {
        CellAnimation *sprite = work->unk38[0];
        int pos[2];

        if (work->unka368) {
            work->unka368 = 0;
            work->unka370 = work->unka36c;
            func_ov001_02262544();
            func_ov001_0226179c(1);
        }
        pos[0] = 0;
        pos[1] = 0x10000;
        G2d_ApplyCellFrame(sprite, (u16)(work->unka370 + 3));
        func_0201c010(2, sprite->cell, pos, 0, 0, 0, 0, 1, 0, 0, 0, 0);

        if (Touch_IsHeld() && work->unka36c) {
            CellAnimation *sprite = work->unk38[0];
            int pos[2];

            pos[0] = 0x4000;
            pos[1] = ((work->unka36c - 1) * 56 + 37) << 12;
            G2d_ApplyCellFrame(sprite, (u16)(work->unka36c + 35));
            func_0201c010(2, sprite->cell, pos, 0, 0, 0, 0, 1, 0, 0, 0, 0);
        }
    }
    if (work->unkbe90) {
        int selected;
        CellAnimation *sprite;
        int pos[2];
        int y = ((work->unkbe90 - 1) * 20 + 31) << 12;

        sprite = work->unk38[0];
        pos[0] = 0x7c000;
        pos[1] = y;
        selected = 0;
        if (work->unka384) {
            if (work->unka384 & 8) {
                selected = 1;
            }
            work->unka384--;
        } else if (!work->unk3e8c && work->unkbe90 == func_ov001_02260828(1)) {
            selected = 1;
        }
        G2d_ApplyCellFrame(sprite, (u16)(selected + 24));
        func_0201c010(2, sprite->cell, pos, 0, 0, 0, 0, 1, 0, 0, 0, 0);
        if (!selected) {
            sprite = work->unk38[5];
            pos[0] = 0x9b000;
            pos[1] = y;
            G2d_ApplyCellFrame(sprite, 26);
            func_0201c010(2, sprite->cell, pos, 0, 0, 0, 0, 2, 0xc000, 0x400, 0, 0);
        }
    }
    if (work->unk0 == 0 && work->unka374 == 2 && work->unk4[work->unka378] != 0) {
        CellAnimation *sprite = work->unk38[0];
        int pos[2];

        pos[0] = (work->unka378 * 32 + 161) << 12;
        pos[1] = 0xa3000;
        G2d_ApplyCellFrame(sprite, 40);
        func_0201c010(2, sprite->cell, pos, 0, 0, 0, 0, 1, 0, 0, 0, 0);
    }
    func_ov001_0226179c(0);
    u32 i;
    u32 first = func_ov000_021b6bc8(&work->unk188);
    for (i = 0; i < 6; i++) {
        CellAnimation *sprite = work->unk38[0];
        Position origin = data_ov001_02262d74;
        Ov001DeckSlot *slot = &work->unk19C[work->unka370 - 1][first + i];
        u32 side = slot->unk0_8;
        u32 group = slot->unk0_9;

        origin.pos[1] += (i * 20) << 12;
        if (slot->unk0 >= 0) {
            G2d_ApplyCellFrame(sprite, (u16)(side + (6 + group * 2)));
            func_0201c010(2, sprite->cell, origin.pos, 0, 0, 0, 0, 1, 0, 0, 0, 0);
        }
    }
    if (Wireless_HasActivity()) {
        Sprite icon;
        int level = Wireless_GetLinkLevel();

        icon.attr01 = 0x40f02000;
        icon.attr2 = 0x4000 | (((level << 8) + 0x18000) / 128);
        MIi_CpuCopy16(&icon, func_020060f0(2, 0), 6);
    }
    for (u32 i = 0; i < 16; i++) {
        NNS_G2dTickCellAnimation(work->unk38[i], 0x1000);
    }
    func_ov001_0225f954();
    if (work->unk3e8c == 5) {
        work->unk3e8c = 0;
        if (work->unk3e94 == 0) {
            if (work->unk0 == 0) {
                Ov001DeckSlot *slot = &work->unk19C[work->unka370 - 1][work->unkbe84];

                if (Recipe_Delete(work->unka370 - 1, work->unkbe84)) {
                    slot->unk0 = -1;
                    slot->unk4.unk18.count = 0;
                    slot->unk4.unk18.fusionCount = 0;
                    slot->unk4.unk18.sideCount = 0;
                    func_ov001_02261b90();
                    func_ov001_0226179c(1);
                    work->unka35c[0]--;
                } else {
                    func_ov001_02262ab0(GameText_Get(0x167));
                }
            } else {
                work->unka374 = 5;
            }
        }
    }
    Ov000_UpdateScreens();
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    func_ov001_0226003c();
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    G3d_ResetDrawingState();
    func_ov000_021b81f4();
    func_ov001_022613e8(&work->unka33c, 0, 0);
    for (u32 i = 0; i < 110; i++) {
        func_ov000_021bb228(&work->unk3f50[i].unk0);
    }
    for (u32 i = 0; i < 110; i++) {
        func_ov000_021bb1ec(&work->unk3f50[i].unk0);
    }
    func_ov001_02260174();
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    if (!func_020091c8()) {
        return 0;
    }
    Scene_SetFunction(func_0201e4f8);
    return 0;
}
