typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

#define EXTENDED_SLOT_SIZE 0x2000       /* 16 palettes of 256 colours */

typedef struct {
    u8 pad0[0x10];
    s16 paletteOffset;
    u8 pad12[2];
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 unk14_5 : 11;
    u8 pad16[2];
    int unk18_0 : 14;
    int extendedSlot : 3;
    int unk18_17 : 15;
    int paletteBytes;
} GraphicsLoadRequest;

typedef struct {
    u32 tag;
    u32 length;
    u32 count;
    u16 colours[1];
} PaletteBlock;

extern void DC_FlushRange(void *start, u32 size);
extern void GX_BeginLoadOBJExtPltt(void);
extern void GX_LoadOBJExtPltt(void *src, int offset, int size);
extern void Vram_EndSpritePaletteLoad(void);
extern void GX_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
extern void Vram_BeginSubSpritePaletteLoad(void);
extern void GXS_LoadOBJExtPltt(const void *src, unsigned int offset, unsigned int size);
extern void Vram_EndSubSpritePaletteLoad(void);
extern void GXS_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
extern void GX_BeginLoadBGExtPltt(void);
extern void GX_LoadBGExtPltt(void *src, int offset, int size);
extern void GX_EndLoadBGExtPltt(void);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern void Vram_BeginSubBgPaletteLoad(void);
extern void GXS_LoadBGExtPltt(const void *src, unsigned int offset, unsigned int size);
extern void Vram_EndSubBgPaletteLoad(void);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);

int func_0201b54c(GraphicsLoadRequest *load, PaletteBlock *palette) {
    int size = load->paletteBytes;
    u16 *colours = palette->colours;
    int slot;
    int slotOffset;

    /* The request can give the size in bytes itself. */
    if (size == 0) {
        size = palette->count * 2;
    }
    slot = load->extendedSlot;
    slotOffset = slot * EXTENDED_SLOT_SIZE;

    if (load->paletteOffset < 0 || slot < 0) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }

    DC_FlushRange(colours, size);

    switch (load->layer) {
    case 4:
        if (load->useExtendedPalette) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(colours, load->paletteOffset + slotOffset, size);
            Vram_EndSpritePaletteLoad();
        } else {
            GX_LoadOBJPltt(colours, load->paletteOffset, size);
        }
        break;
    case 9:
        if (load->useExtendedPalette) {
            Vram_BeginSubSpritePaletteLoad();
            GXS_LoadOBJExtPltt(colours, load->paletteOffset + slotOffset, size);
            Vram_EndSubSpritePaletteLoad();
        } else {
            GXS_LoadOBJPltt(colours, load->paletteOffset, size);
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
        if (load->useExtendedPalette) {
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(colours, load->paletteOffset + slotOffset, size);
            GX_EndLoadBGExtPltt();
        } else {
            GX_LoadBGPltt(colours, load->paletteOffset, size);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        if (load->useExtendedPalette) {
            Vram_BeginSubBgPaletteLoad();
            GXS_LoadBGExtPltt(colours, load->paletteOffset + slotOffset, size);
            Vram_EndSubBgPaletteLoad();
        } else {
            GXS_LoadBGPltt(colours, load->paletteOffset, size);
        }
        break;
    }

    return 0;
}
