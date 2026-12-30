typedef unsigned int u32;

typedef struct GraphicsFile GraphicsFile;

typedef struct {
    char pad0[0x3ac];
    GraphicsFile *unk3AC;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;

extern void *Layer_GetTiles(int layer);
extern char *GraphicsFile_GetSpriteTiles(GraphicsFile *file);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_ov015_02264cd4(int slot, int id) {
    char *dst = (char *)Layer_GetTiles(4) + 0x2100 + slot * 0x100;

    MIi_CpuCopyFast(GraphicsFile_GetSpriteTiles(data_ov015_0226b4a8.unk3AC) + (id - 1) * 0x100, dst, 0x100);
}
