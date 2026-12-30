typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa50];
    int unka50;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x5e];
    u16 unk5E;
    u8 pad60[0x6e - 0x60];
    u16 unk6E;
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];
extern Unk_02282a4c data_ov020_02282a4c;
extern int Card_IsMonster(int id);
extern int func_ov020_021ca0fc(int player);
extern int Ov020_IsSpellTrapSetBlocked(int cardId);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Card_HasSameName(int first, int second);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_0223a3c8(int player, int area, int index) {
    int eligible;
    int id;

    if (player == data_ov020_0228204c.unka50 && area == 11) {
        id = data_ov020_0228104c[player & 1].unk158[index].id;
        eligible = 0;
        switch (data_ov020_02282a4c.unk6E) {
        case 0x132b:
            eligible = 1;
            break;
        case 0x137c:
            eligible = !Card_IsMonster(id) && func_ov020_021ca0fc(player) &&
                    !Ov020_IsSpellTrapSetBlocked(id);
            break;
        case 0x135b:
        case 0x1579:
            eligible = Ov020_CountListableCards(player, data_ov020_02282a4c.unk6E, index);
            break;
        case 0x16d3:
            eligible = Card_HasSameName(id, data_ov020_02282a4c.unk5E);
            break;
        case 0x1888:
            eligible = Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                    data_ov020_0228104c[player & 1].unk158[index].index * 2 +
                    data_ov020_0228104c[player & 1].unk158[index].player) == 0;
            break;
        }
        if (eligible != 0) {
            return 0x800;
        }
    }
    return 0;
}
