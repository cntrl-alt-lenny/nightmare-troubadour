typedef unsigned short u16;
typedef unsigned int u32;

typedef struct VramBlock VramBlock;

typedef struct {
    char pad0[0x18];
    u32 address;
} ModelTexture;

typedef struct {
    const void *colours;
    char pad4[4];
    u32 address;
} ModelPalette;

typedef struct {
    char pad0[0x68];
    u32 unk68_0 : 1;
    u32 uploading : 1;
    u32 unk68_2 : 22;
    u32 uploadCount : 6;
    u32 unk68_30 : 2;
} Object;

typedef struct {
    void *item;
    int kind;
    Object *object;
    u32 useExistingAddress : 1;
    u32 offset : 22;
    u32 unkc_23 : 7;
    u32 compressedExtra : 1;
    u32 acquire : 1;
    void *source;
    u32 size;
} VramUpload;

typedef struct {
    char pad0[0x1940];
    VramUpload uploads[0x100];
    u16 firstUpload;
    u16 nextUpload;
    u16 uploadCount;
} TextureVram;

typedef struct {
    char pad0[0x40];
    u16 firstUpload;
    u16 nextUpload;
    u16 uploadCount;
} UploadQueue;

extern UploadQueue data_02186228;
extern TextureVram gTextureVram;

extern VramBlock *TextureVram_FindReusableTexture(ModelTexture *query);
extern VramBlock *func_0200fef0(ModelPalette *query);
extern int func_0200fbe0(void *item, VramBlock *block, int kind, int unk3, int unk4);
extern unsigned int TextureVram_FindTextureSpace(ModelTexture *texture);
extern u32 func_0200f750(ModelPalette *palette);
extern void func_0200ed30(void);
extern void DC_FlushRange(void *start, u32 size);
extern void GX_BeginLoadTex(void);
extern void GX_LoadTex(const void *src, u32 offset, u32 size);
extern void GX_EndLoadTex(void);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(const void *source, unsigned int offset, unsigned int size);
extern void GX_EndLoadTexPltt(void);

int func_0200ed34(void) {
    TextureVram *vram = &gTextureVram;
    VramUpload *upload;

    if (data_02186228.uploadCount == 0) {
        return 0;
    }
    if (vram->nextUpload == vram->firstUpload) {
        return 0;
    }
    upload = &vram->uploads[vram->firstUpload];
    if (upload->object != 0) {
        switch (upload->kind) {
        case 0: {
            ModelTexture *item = upload->item;

            if (!upload->useExistingAddress) {
                VramBlock *block = TextureVram_FindReusableTexture(item);

                if (block != 0) {
                    if (upload->acquire) {
                        if (!func_0200fbe0(item, block, 0, 0, 0)) {
                            return 0;
                        }
                    }
                    break;
                } else {
                    u32 address = TextureVram_FindTextureSpace(item);

                    if (address == 0x80000) {
                        func_0200ed30();
                        for (;;) {
                        }
                    }
                    item->address = address;
                    if (upload->acquire) {
                        if (!func_0200fbe0(item, 0, 0, 0, 0)) {
                            return 0;
                        }
                    }
                }
            }
            DC_FlushRange(upload->source, upload->size);
            GX_BeginLoadTex();
            if (upload->compressedExtra) {
                if (item->address < 0x20000) {
                    GX_LoadTex(upload->source, (item->address >> 1) + 0x20000, upload->size);
                } else {
                    GX_LoadTex(upload->source, ((item->address - 0x40000) >> 1) + 0x30000, upload->size);
                }
            } else {
                GX_LoadTex(upload->source, item->address + upload->offset, upload->size);
            }
            GX_EndLoadTex();
            break;
        }
        case 1: {
            ModelPalette *item = upload->item;

            if (!upload->useExistingAddress) {
                VramBlock *block = func_0200fef0(item);

                if (block != 0) {
                    if (upload->acquire) {
                        if (!func_0200fbe0(item, block, 1, 0, 0)) {
                            return 0;
                        }
                    }
                    break;
                } else {
                    u32 address = func_0200f750(item);

                    if (address == 0x80000) {
                        func_0200ed30();
                        for (;;) {
                        }
                    }
                    item->address = address;
                    if (upload->acquire) {
                        if (!func_0200fbe0(item, 0, 1, 0, 0)) {
                            return 0;
                        }
                    }
                }
            }
            DC_FlushRange(upload->source, upload->size);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(upload->source, item->address + upload->offset, upload->size);
            GX_EndLoadTexPltt();
            break;
        }
        default:
            return 0;
        }
    }
    vram->uploadCount--;
    if (upload->object != 0) {
        upload->object->uploadCount--;
        if (upload->object->uploadCount == 0) {
            upload->object->uploading = 0;
        }
    }
    vram->firstUpload++;
    if (vram->firstUpload >= 0x100) {
        vram->firstUpload = 0;
    }
    return 1;
}
