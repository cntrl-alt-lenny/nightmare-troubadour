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
extern u32 Card_GetAttribute(int id);

int Ov020_AiRepliesWithEarthshaker(Ov020Effect *effect) {
    int slot;
    int previous = 0;
    int id;

    for (slot = 0; slot <= 4; slot++) {
        id = func_ov020_021ca8b8(1 - effect->player, slot)->unk0;
        if (id != 0 && func_ov020_021ca8b8(1 - effect->player, slot)->unkC != 0 &&
                previous != Card_GetAttribute(id) && (int)Card_GetAttribute(id) < 7) {
            if (previous != 0) {
                return 1;
            }
            previous = Card_GetAttribute(id);
        }
    }
    return 0;
}
