#include "../game/object3d.h"

extern VramBlock *TextureVram_FindReusableTexture(ModelTexture *query);
extern VramBlock *func_0200fcfc(ModelPalette *query);
extern int func_0200f9ec(void *item, VramBlock *block, int kind, int unk3, int unk4);
extern unsigned int TextureVram_FindTextureSpace(ModelTexture *texture);
extern u32 func_0200f55c(ModelPalette *palette);
extern void func_0200eb3c(void);
extern void func_020484c8(const void *start, u32 size);
extern void GX_BeginLoadTex(void);
extern void GX_LoadTex(const void *src, u32 offset, u32 size);
extern void GX_EndLoadTex(void);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(const void *source, unsigned int offset, unsigned int size);
extern void GX_EndLoadTexPltt(void);

int func_0200eb40(void) {
    TextureVram *vram = &gTextureVram;
    VramUpload *upload;

    if (data_0218486c.uploadCount == 0) {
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
                        if (!func_0200f9ec(item, block, 0, 0, 0)) {
                            return 0;
                        }
                    }
                    break;
                } else {
                    u32 address = TextureVram_FindTextureSpace(item);

                    if (address == 0x80000) {
                        func_0200eb3c();
                        for (;;) {
                        }
                    }
                    item->address = address;
                    if (upload->acquire) {
                        if (!func_0200f9ec(item, 0, 0, 0, 0)) {
                            return 0;
                        }
                    }
                }
            }
            func_020484c8(upload->source, upload->size);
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
                VramBlock *block = func_0200fcfc(item);

                if (block != 0) {
                    if (upload->acquire) {
                        if (!func_0200f9ec(item, block, 1, 0, 0)) {
                            return 0;
                        }
                    }
                    break;
                } else {
                    u32 address = func_0200f55c(item);

                    if (address == 0x80000) {
                        func_0200eb3c();
                        for (;;) {
                        }
                    }
                    item->address = address;
                    if (upload->acquire) {
                        if (!func_0200f9ec(item, 0, 1, 0, 0)) {
                            return 0;
                        }
                    }
                }
            }
            func_020484c8(upload->source, upload->size);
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
