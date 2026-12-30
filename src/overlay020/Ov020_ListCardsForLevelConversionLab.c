typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    char pad0[0x158];
    UnkCard hand[80];
    char pad298[0x534];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Card_IsMonster(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForLevelConversionLab(int player, int unusedCard, int handIndex) {
    if (Card_IsMonster(data_ov020_0228104c[player & 1].hand[handIndex].id) == 0) {
        return;
    }
    func_ov020_022222b8(player, 0xb, handIndex);
}
