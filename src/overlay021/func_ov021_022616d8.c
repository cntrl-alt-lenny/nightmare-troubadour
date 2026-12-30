#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    char padc[0x28];
} TextState;

typedef struct {
    char pad0[0xba8];
    char unkba8[2];
    char padbaa[0x30];
    char unkbda[2];
    char padbdc[0x34];
    int unkc10;
} Struct_02094160;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    void *unk10[2];
    void *unk18;
    void *unk1c;
} Unk_021c7b80;

typedef struct {
    char pad0[0x68];
    int unk68;
    int unk6c[2];
    int unk74[2];
    char pad7c[0xc];
    int unk88;
    char pad8c[0x128];
    Unk_021c7b80 unk1b4;
} Unk_ov021_022622e0;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

extern void *data_02096f90;
extern TextState data_02093df0;
extern Struct_02094160 gSharedState;
extern char data_02094d0a[];
extern char data_02094d3c[2][0x18];
extern Unk_ov021_022622e0 data_ov021_022622e0;
extern Struct_02096fa8 data_02096fa8;
extern u16 data_02060934[];
extern const char data_ov021_022621ac[];

extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern void Text_InitArea(TextState *text, int width, int height);
extern void func_02005c1c(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void func_ov021_0226191c(char *src, int offset);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *heap, void *block);
extern void GX_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
extern void GXS_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
extern void func_ov021_02261f40(Unk_021c7b80 *arg0, const char *name, int arg2, int arg3, int arg4);

void func_ov021_022616d8(void) {
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;
    int first;
    int second;
    int i;
    int player;
    int j;
    int other;
    char *tiles;

    tiles = NNS_FndAllocFromExpHeapEx(data_02096f90, 0x400, 4);
    if (tiles) {
        func_02007564(tiles, 0);
    }
    Text_InitArea(&data_02093df0, 0x10, 2);
    func_02005c1c(8);
    for (i = 0; i < 2; i++) {
        first = gSharedState.unkc10;
        player = first ^ i;
        MI_CpuClearFast(tiles, 0x400);
        Text_SetWidthModeForLanguage(gSharedState.unkba8[player]);
        Text_DrawWithOutline(&data_02093df0, data_02094d0a + player * 0x18, tiles, 1, 1, 0xe);
        func_ov021_0226191c(tiles, 0x15000 + i * 0x400);
        data_ov021_022622e0.unk6c[i] = data_02093df0.unk8;
    }
    func_02005c1c(4);
    for (j = 0; j < 2; j++) {
        second = gSharedState.unkc10;
        other = second ^ j;
        MI_CpuClearFast(tiles, 0x400);
        Text_SetWidthModeForLanguage(gSharedState.unkbda[other]);
        Text_DrawWithOutline(&data_02093df0, data_02094d3c[other], tiles, 1, 1, 0xc);
        func_ov021_0226191c(tiles, 0x15800 + j * 0x400);
        data_ov021_022622e0.unk74[j] = data_02093df0.unk8;
    }
    Text_SetWidthModeForLanguage(data_02096fa8.unk4_0);
    func_02007320((Ov000TextureNode *)tiles);
    NNS_FndFreeToExpHeap(data_02096f90, tiles);
    GX_LoadOBJPltt(data_02060934, 0, 0x20);
    GXS_LoadOBJPltt(data_02060934, 0, 0x20);
    func_ov021_02261f40(&work->unk1b4, data_ov021_022621ac, 1, 0x16c00, 1);
    func_ov021_02261f40(&work->unk1b4, data_ov021_022621ac, 2, 0x16c00, 1);
}
