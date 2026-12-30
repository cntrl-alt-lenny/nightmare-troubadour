#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    unsigned int unk18_0 : 14;
    unsigned int unk18_14 : 3;
    unsigned int unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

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
    char pad0[0x8c];
    int unk8c;
} Unk_ov021_022622e0;

typedef struct {
    char pad0[0xb70];
    int unkB70;
    char padB74[4];
    int unkB78;
} Struct_02094160;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} TextState;

extern Unk_021c7b80 data_ov021_02262474;
extern const char data_ov021_02262174[];
extern const char data_ov021_02262188[];
extern Struct_02094160 gSharedState;
extern void *data_02096f90;
extern TextState data_02093df0;
extern Unk_ov021_022622e0 data_ov021_022622e0;

extern void func_ov021_02261f40(Unk_021c7b80 *arg0, const char *name, int arg2, int arg3, int arg4);
extern char *GameText_Get(int id);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void func_ov021_0226191c(char *src, int offset);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);
extern void *func_02006d98(const char *name, int align);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void func_ov021_02261174(void) {
    char *string;
    char *tiles;
    void *file;
    void **heap;

    func_ov021_02261f40(&data_ov021_02262474, data_ov021_02262174, 1, 0, 0);
    string = GameText_Get(0xc9);
    if (gSharedState.unkB70 == 1) {
        string = GameText_Get(gSharedState.unkB78 + 0xca);
    }
    heap = &data_02096f90;
    tiles = NNS_FndAllocFromExpHeapEx(*heap, 0x400, 4);
    if (tiles) {
        func_02007564(tiles, 0);
    }
    MI_CpuClearFast(tiles, 0x400);
    Text_Draw(&data_02093df0, string, tiles, 0, 2, 0xc);
    func_ov021_0226191c(tiles, 0x16000);
    data_ov021_022622e0.unk8c = data_02093df0.unk8;
    func_02007320((Ov000TextureNode *)tiles);
    NNS_FndFreeToExpHeap(*heap, tiles);

    file = func_02006d98(data_ov021_02262188, 4);
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.layer = 4;
        load.file = file;
        load.tileOffset = -1;
        load.paletteOffset = 0x20;
        GraphicsLoad_Run(&load);
    }
    func_02006d70(file);
}
