#include "game/memory_clear.h"

typedef struct {
    const void *unk0;
    char pad4[0x164];
} ScriptModel;

typedef struct {
    unsigned char format;
    char pad1[3];
    unsigned short width;
    unsigned short height;
    char pad8[0x14];
    unsigned int opaque;
} ModelTexture;

extern ScriptModel data_02190a94[0x80];
extern ModelTexture data_0219be94;

int func_02023d80(void) {
    ModelTexture *const texture = &data_0219be94;
    MI_CpuClear32(data_02190a94, sizeof(data_02190a94) + sizeof(*texture));
    texture->format = 5;
    texture->width = 0x80;
    texture->height = 0x80;
    texture->opaque = 0;
    return 1;
}
