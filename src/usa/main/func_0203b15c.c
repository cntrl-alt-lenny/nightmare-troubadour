typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[8];
} G3dDictionary;
typedef struct G3dResName G3dResName;

typedef struct {
    char pad0[8];
    u32 unk8;
    char padc[0xc];
    u32 unk18;
    char pad1c[0x20];
    G3dDictionary dict;
} TextureResource;

typedef struct {
    u32 param;
    u32 size;
} TextureData;

typedef struct {
    u32 flags;
    char pad4[0xc];
    u32 unk10;
    u32 unk14;
    char pad18[0x14];
    u16 width;
    u16 height;
    int scaleW;
    int scaleH;
} MaterialResult;

extern void *NNS_G3dGetResDataByName(const G3dDictionary *dict, const G3dResName *name);
extern int Fx_Divide(int numerator, int denominator);

void func_0203b15c(TextureResource *texture, const G3dResName *name, MaterialResult *result) {
    TextureData *data = NNS_G3dGetResDataByName(&texture->dict, name);
    u32 base;
    u32 w;
    u32 h;

    if ((data->param & 0x1c000000) != 0x14000000) {
        base = texture->unk8 & 0xffff;
    } else {
        base = texture->unk18 & 0xffff;
    }
    result->unk10 &= 0xc00f0000;
    result->unk10 |= data->param + base;
    result->width = data->size & 0x7ff;
    result->height = (data->size & 0x3ff800) >> 11;
    w = data->size & 0x7ff;
    h = (data->size >> 11) & 0x7ff;
    result->scaleW = (w == result->width) ? 0x1000 : Fx_Divide(w << 12, result->width << 12);
    result->scaleH = (h == result->height) ? 0x1000 : Fx_Divide(h << 12, result->height << 12);
}
