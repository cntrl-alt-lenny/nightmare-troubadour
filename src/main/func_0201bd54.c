typedef struct {
    int format;
    int extended;
    int unk8;
    void *data;
} SpritePalette;

typedef struct {
    int format;
    int extended;
    int location[3];
} SpritePaletteLocation;

extern void GX_BeginLoadOBJExtPltt(void);
extern void GX_LoadOBJExtPltt(void *src, int offset, int size);
extern void Vram_EndSpritePaletteLoad(void);
extern void GX_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
extern void Vram_BeginSubSpritePaletteLoad(void);
extern void GXS_LoadOBJExtPltt(const void *src, unsigned int offset, unsigned int size);
extern void Vram_EndSubSpritePaletteLoad(void);
extern void GXS_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(const void *source, unsigned int offset, unsigned int size);
extern void GX_EndLoadTexPltt(void);
extern void NNS_G2dSetImagePaletteLocation(SpritePaletteLocation *palette, int engine, int offset);

void func_0201bd54(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size) {
    switch (engine) {
    case 1:
        if (palette->extended != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(palette->data, offset, size);
            Vram_EndSpritePaletteLoad();
        } else {
            GX_LoadOBJPltt(palette->data, offset, size);
        }
        break;
    case 2:
        if (palette->extended != 0) {
            Vram_BeginSubSpritePaletteLoad();
            GXS_LoadOBJExtPltt(palette->data, offset, size);
            Vram_EndSubSpritePaletteLoad();
        } else {
            GXS_LoadOBJPltt(palette->data, offset, size);
        }
        break;
    case 0:
        GX_BeginLoadTexPltt();
        GX_LoadTexPltt(palette->data, offset, size);
        GX_EndLoadTexPltt();
        break;
    }
    location->format = palette->format;
    location->extended = palette->extended;
    NNS_G2dSetImagePaletteLocation(location, engine, offset);
}
