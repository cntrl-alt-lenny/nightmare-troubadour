typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_021f3a44(int player, int count, int excludedCopy, int monstersOnly, int spellsOnly) {
    u32 i;
    int id;
    int usable;

    i = 0;
    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            id = data_ov020_0228104c[player & 1].hand[i].id;
            usable = id > 0;
            if (excludedCopy == data_ov020_0228104c[player & 1].hand[i].player +
                    data_ov020_0228104c[player & 1].hand[i].index * 2) {
                usable = 0;
            }
            if (monstersOnly && !Card_IsMonster(id)) {
                usable = 0;
            }
            if (spellsOnly && Card_GetType(id) != 0x16) {
                usable = 0;
            }
            if (Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                    data_ov020_0228104c[player & 1].hand[i].player +
                    data_ov020_0228104c[player & 1].hand[i].index * 2)) {
                usable = 0;
            }
            if (usable) {
                count--;
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].handCount);
    }
    return count <= 0;
}
