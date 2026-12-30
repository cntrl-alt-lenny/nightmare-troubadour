typedef unsigned int u32;

typedef struct {
    int unk0;
    u32 unk4;
    u32 unk8;
} UnkTexture;

extern int (*gGfdFreeTexVramFunc)(u32 key);
extern int (*gGfdFreePlttVram)(u32 key);

void func_ov001_022613a4(UnkTexture *texture) {
    gGfdFreeTexVramFunc(texture->unk4);
    gGfdFreePlttVram(texture->unk8);
    texture->unk4 = 0;
    texture->unk8 = 0;
}
