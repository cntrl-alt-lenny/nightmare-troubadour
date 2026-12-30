typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281058[];
extern int Ov020_CountActiveCards(int id);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_021f38d4(int player, int remaining, int excluded, int check, int kind) {
    u32 i;
    int id;
    int allowed;

    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            id = data_ov020_0228104c[player & 1].unk158[i].id;
            allowed = id > 0;
            if (excluded == data_ov020_0228104c[player & 1].unk158[i].player +
                    data_ov020_0228104c[player & 1].unk158[i].index * 2) {
                allowed = 0;
            }
            if (check != 0 && Card_IsMonster(id) == 0) {
                allowed = 0;
            }
            if (kind != 0 && Card_GetType(id) != 0x16) {
                allowed = 0;
            }
            if (Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                    data_ov020_0228104c[player & 1].unk158[i].player +
                    data_ov020_0228104c[player & 1].unk158[i].index * 2) != 0) {
                allowed = 0;
            }
            if (allowed) {
                remaining--;
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unkC);
    }
    return remaining <= 0;
}
