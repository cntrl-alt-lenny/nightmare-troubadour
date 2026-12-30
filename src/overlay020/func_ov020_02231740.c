typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    int unk0;
    int unk4;
    u8 pad8[8];
    int unk10;
    int unk14;
    u8 pad18[4];
    int unk1C;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;

extern int func_ov020_021c0420(int player, int slot, int opposing);
extern int func_ov020_021c45c8(int player, int cardId);
extern void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern int func_ov020_021c44b4(int cardId, int player, int slot);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int func_ov020_02231740(int player) {
    int i;
    int tolls;
    int copies;
    int opponent = gOv020_Battle.unk4;

    if (gOv020_Battle.unk10 != 0) {
        return 1;
    }
    gOv020_Battle.unk10 = 1;
    if (func_ov020_021c0420(player, gOv020_Battle.unk1C, 1) == 0) {
        copies = func_ov020_021c45c8(opponent, 0x131d);
        if (copies > 0) {
            Ov020_QueueShowActiveCardEffects(opponent, 0x131d);
            Ov020_SendDeckTopToGrave(player, copies, 1);
        }
    }
    tolls = func_ov020_021c44b4(0x1320, player, gOv020_Battle.unk1C);
    if (tolls > 0) {
        Ov020_QueueShowActiveCardEffects(-1, 0x1320);
        for (i = 0; i < tolls; i++) {
            Ov020_QueueLoseLifePointsAsCost(player, 500);
        }
    }
    return 1;
}
