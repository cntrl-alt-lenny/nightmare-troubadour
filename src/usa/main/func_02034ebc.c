typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[8];
    u32 unk8;
    char padC[4];
    u16 unk10;
    char pad12[6];
    u32 unk18;
    char pad1C[4];
    u16 unk20;
} G3dTex;

void func_02034ebc(G3dTex *tex, u32 *texKey, u32 *tex4x4Key) {
    tex->unk10 &= ~1;
    tex->unk20 &= ~1;
    *texKey = tex->unk8;
    tex->unk8 = 0;
    *tex4x4Key = tex->unk18;
    tex->unk18 = 0;
}
