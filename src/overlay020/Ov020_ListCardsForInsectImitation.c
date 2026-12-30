typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x284];
    UnkCard unk298[1];
    u8 pad29c[0x530];
} UnkPlayer;

extern Unk_Player data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];

extern u32 Card_GetType(int id);
extern u32 Card_GetLevel(int id);
extern int func_ov020_021c9d80(int player, int cardId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForInsectImitation(int player, int unusedCard, int tributeLevel) {
    u32 oldLevel = tributeLevel;
    u32 i = 0;
    int id;
    u32 newLevel;

    if (data_ov020_0228105c[player & 1].unk0 > i) {
        do {
            id = data_ov020_0228104c[player & 1].unk298[i].id;
            if (Card_GetType(id) == 0xa && (newLevel = oldLevel + 1) == Card_GetLevel(id) &&
                    func_ov020_021c9d80(player, (u16)id) != 0 &&
                    Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                            data_ov020_0228104c[player & 1].unk298[i].unk0_22 * 2 +
                            data_ov020_0228104c[player & 1].unk298[i].unk0_13) == 0) {
                func_ov020_022222b8(player, 0xd, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
}
