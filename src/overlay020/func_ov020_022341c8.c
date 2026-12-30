typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];

extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c45c8(int player, int cardId);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);

int func_ov020_022341c8(int player) {
    if (Ov020_CountActiveCards(0x1401) == 0) {
        u32 limit = 6;
        u32 count;

        if (Ov020_SlotHasEffect(player, 11, 0x159f) != 0) {
            limit = 7;
        }
        if (func_ov020_021c45c8(1 - player, 0x1800) != 0) {
            limit = 5;
        }
        count = data_ov020_02281058[player & 1].unk0;
        if (count > limit) {
            Ov020_RequestDiscard(player, count - limit, 0, 0);
            return 0;
        }
    }
    return 1;
}
