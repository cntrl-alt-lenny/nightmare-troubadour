#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/save.h"
#include "../game/text.h"
#include <nnsys/fnd_heap.h>
#include "../game/shared_scene.h"
#include "../game/ov021_shared.h"

extern void *data_020956d0;
extern TextState data_02092530;
extern char data_0209344a[];
extern char data_0209347c[2][0x18];
extern u16 data_0205fc48[];
extern const char data_ov021_022791cc[];

extern void func_02007488(void *block, int group);
extern void func_02005b44(int mask);
extern void func_ov021_0227893c(char *src, int offset);
extern void func_02007244(void *block);
extern void GX_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
extern void GXS_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
extern void func_ov021_02278f5c(Ov021_02262028 *arg0, const char *name, int arg2, int arg3, int arg4);

void func_ov021_022786f8(void) {
    Ov021SceneState *work = &data_ov021_022792e0;
    int first;
    int second;
    int i;
    int player;
    int j;
    int other;
    char *tiles;

    tiles = NNS_FndAllocFromExpHeapEx(data_020956d0, 0x400, 4);
    if (tiles) {
        func_02007488(tiles, 0);
    }
    Text_InitArea(&data_02092530, 0x10, 2);
    func_02005b44(8);
    for (i = 0; i < 2; i++) {
        first = gSharedState.player;
        player = first ^ i;
        MI_CpuClearFast(tiles, 0x400);
        Text_SetWidthModeForLanguage(gSharedState.nameLanguages[player]);
        Text_DrawWithOutline(&data_02092530, data_0209344a + player * 0x18, tiles, 1, 1, 0xe);
        func_ov021_0227893c(tiles, 0x15000 + i * 0x400);
        data_ov021_022792e0.unk6c[i] = data_02092530.x;
    }
    func_02005b44(4);
    for (j = 0; j < 2; j++) {
        second = gSharedState.player;
        other = second ^ j;
        MI_CpuClearFast(tiles, 0x400);
        Text_SetWidthModeForLanguage(gSharedState.deckNameLanguages[other]);
        Text_DrawWithOutline(&data_02092530, data_0209347c[other], tiles, 1, 1, 0xc);
        func_ov021_0227893c(tiles, 0x15800 + j * 0x400);
        data_ov021_022792e0.unk74[j] = data_02092530.x;
    }
    Text_SetWidthModeForLanguage(gSave.language);
    func_02007244((Ov000TextureNode *)tiles);
    NNS_FndFreeToExpHeap(data_020956d0, tiles);
    GX_LoadOBJPltt(data_0205fc48, 0, 0x20);
    GXS_LoadOBJPltt(data_0205fc48, 0, 0x20);
    func_ov021_02278f5c(&work->unk194[1], data_ov021_022791cc, 1, 0x16c00, 1);
    func_ov021_02278f5c(&work->unk194[1], data_ov021_022791cc, 2, 0x16c00, 1);
}
