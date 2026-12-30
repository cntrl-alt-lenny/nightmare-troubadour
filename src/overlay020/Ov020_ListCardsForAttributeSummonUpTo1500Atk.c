typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x284];
    UnkCard unk298[0x14d];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_0228105c[];

extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern u32 Card_GetAttribute(int id);
extern int func_ov020_021c9d80(int player, int cardId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForAttributeSummonUpTo1500Atk(int player, int card) {
    u32 i = 0;
    int id;

    if (data_ov020_0228105c[player & 1].unk0 > i) {
        do {
            id = data_ov020_0228104c[player & 1].unk298[i].id;
            if (Card_IsMonster(id) && Card_GetAttackOrUnknown(id) <= 0x5dc &&
                    Card_GetAttribute(id) == Card_GetAttribute(card) &&
                    func_ov020_021c9d80(player, (u16)id)) {
                if (!Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                        data_ov020_0228104c[player & 1].unk298[i].unk0_22 * 2 +
                        data_ov020_0228104c[player & 1].unk298[i].unk0_13)) {
                    func_ov020_022222b8(player, 13, i);
                }
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
}
