typedef unsigned char u8;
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

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_02237290(int id);

int Ov020_AiRepliesWithSolomonsLawbook(Ov020Effect *effect) {
    int slot;

    if (data_ov020_0228204c.unk9B0 == effect->player) {
        return 0;
    }
    for (slot = 0; slot <= 10; slot++) {
        if (func_ov020_021ca8b8(effect->player, slot)->unk0 != 0) {
            if (((func_ov020_021ca8b8(effect->player, slot)->unk14 >> 5) & 1) == 0) {
                if (func_ov020_02237290(func_ov020_021ca8b8(effect->player, slot)->unk0) > 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
