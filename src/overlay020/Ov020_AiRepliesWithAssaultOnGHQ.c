typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 cardId;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202b314(int cardId);

int Ov020_AiRepliesWithAssaultOnGHQ(Ov020Effect *effect) {
    int slot;

    for (slot = 0; slot < 5; slot++) {
        int cardId = func_ov020_021ca8b8(effect->player, slot)->unk0;

        if (func_ov020_021ca8b8(effect->player, slot)->unkC != 0 && func_0202b314(cardId)) {
            return 1;
        }
    }
    return 0;
}
