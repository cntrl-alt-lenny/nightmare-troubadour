#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct TextState {
    u32 width, height;
    int x, y;
    char pad10[0x24];
} TextState;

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
    int step;
    int unk4;
    char pad8[0x50];
    int unk58;
    char pad5c[0x34];
    int unk90[2];
    int unk98;
    u16 unk9c[16];
    char padbc[0x118];
    Unk_021c7b80 unk1d4;
    Unk_021c7b80 unk1f4;
} Unk_ov021_022622e0;

extern TextState data_02093df0;
extern Unk_ov021_022622e0 data_ov021_022622e0;
extern char *GameText_Get(int id);

extern void *data_02096f90;
extern const char data_ov021_02262154[];
extern const char data_ov021_02262164[];

extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void func_ov021_0226191c(char *src, int offset);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *heap, void *p);
extern void func_ov021_02261f40(Unk_021c7b80 *arg0, const char *name, int arg2, int arg3, int arg4);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_ov021_022605d8(void) {
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;
    int i;
    char *tiles = NNS_FndAllocFromExpHeapEx(data_02096f90, 0x400, 4);

    if (tiles != 0) {
        func_02007564(tiles, 0);
    }
    for (i = 0; i < 2; i++) {
        MI_CpuClearFast(tiles, 0x400);
        Text_DrawWithOutline(&data_02093df0, GameText_Get(i + 0xcd), tiles, 1, 2, 12);
        func_ov021_0226191c(tiles, 0x16400 + i * 0x400);
        work->unk90[i] = data_02093df0.x;
    }
    func_02007320((Ov000TextureNode *)tiles);
    NNS_FndFreeToExpHeap(data_02096f90, tiles);
    func_ov021_02261f40(&work->unk1d4, data_ov021_02262154, 1, 0x1a400, 2);
    func_ov021_02261f40(&work->unk1d4, data_ov021_02262154, 2, 0x1a400, 2);
    func_ov021_02261f40(&work->unk1f4, data_ov021_02262164, 1, 0x1c400, -2);
    func_ov021_02261f40(&work->unk1f4, data_ov021_02262164, 2, 0x1c400, -2);
    MIi_CpuCopyFast((void *)0x5000640, work->unk9c, 0x20);
}
