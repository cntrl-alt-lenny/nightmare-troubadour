typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define BLOCK_IMAGE 0x45474d49      /* "IMGE" */
#define BLOCK_PALETTE 0x544c4150    /* "PALT" */
#define IMAGE_FORMAT_4X4 5

typedef struct {
    u8 pad0[0xc];
    u16 headerSize;
    u16 count;
} GraphicsFile;

typedef struct {
    u32 tag;
    u32 length;
} GraphicsBlock;

typedef struct {
    u32 tag;
    u32 length;
    u32 count;
    u16 colours[1];
} PaletteBlock;

typedef struct {
    u32 tag;
    u32 length;
    u8 format;
    u8 width;
    u8 height;
    u8 padb[5];
    u32 size;
    char data[1];
} ImageBlock;

extern void DC_FlushRange(void *start, u32 size);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(const void *source, unsigned int offset, unsigned int size);
extern void GX_EndLoadTexPltt(void);
extern void GX_BeginLoadTex(void);
extern void GX_LoadTex(const void *src, u32 offset, u32 size);
extern void GX_EndLoadTex(void);

/* Sends the images and palettes of a file to texture memory. texture and palette are offsets there;
 * a negative one leaves that part out. */
int func_0201a80c(GraphicsFile *file, int texture, int palette) {
    int count = file->count;
    GraphicsBlock *block = (GraphicsBlock *)((char *)file + file->headerSize);
    int i;
    int size;
    char *data;

    for (i = 0; i < count; i++) {
        switch (block->tag) {
        case BLOCK_PALETTE: {
            PaletteBlock *palt = (PaletteBlock *)block;
            u16 *colours = palt->colours;

            size = palt->count * 2;

            if (size != 0 && palette >= 0) {
                DC_FlushRange(colours, size);
                GX_BeginLoadTexPltt();
                GX_LoadTexPltt(colours, palette, size);
                GX_EndLoadTexPltt();
            }
            break;
        }
        case BLOCK_IMAGE: {
            ImageBlock *image = (ImageBlock *)block;

            size = image->size;
            data = image->data;

            if (size != 0 && texture >= 0) {
                if (image->format == IMAGE_FORMAT_4X4) {
                    int width = 1 << (image->width + 3);
                    int height = 1 << (image->height + 3);
                    u32 imageSize = size;       /* of both tables */

                    size = width * height / 4;
                    DC_FlushRange(data, imageSize);
                    GX_BeginLoadTex();
                    GX_LoadTex(data, texture, size);
                    /* The second table goes to 0x20000 for the first 0x20000 bytes of textures, and
                     * to 0x30000 for those from 0x40000. */
                    GX_LoadTex(data + ((size + 3) & ~3), (u32)texture < 0x20000 ?
                        ((u32)texture / 2 + 0x20000) : (((u32)texture - 0x40000) / 2 + 0x30000),
                        (int)size / 2);
                    GX_EndLoadTex();
                } else {
                    DC_FlushRange(data, size);
                    GX_BeginLoadTex();
                    GX_LoadTex(data, texture, size);
                    GX_EndLoadTex();
                }
            }
            break;
        }
        }
        block = (GraphicsBlock *)((char *)block + block->length);
    }
    return 0;
}
