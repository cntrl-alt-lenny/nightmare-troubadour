typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c2dfc(int player, int slot);

int Ov020_AiRepliesWithAquaChorus(Ov020Effect *effect) {
    int slot;

    for (slot = 0; slot < 5; slot++) {
        if (func_ov020_021ca8b8(effect->player, slot)->unk0 != 0 &&
                func_ov020_021ca8b8(effect->player, slot)->unkC != 0) {
            if (func_ov020_021c2dfc(effect->player, slot) > 0) {
                return 1;
            }
        }
    }
    return 0;
}
