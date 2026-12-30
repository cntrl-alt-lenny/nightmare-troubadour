typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern u16 Ov020_GetCaptureSource(int player, int slot);

int func_ov020_021e7798(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    switch (func_ov020_021ca8b8(player, slot)->id) {
    case 0x1281:
    case 0x1284:
        return Ov020_GetCaptureSource(player, slot) == 0xffff;
    }
    return 0;
}
