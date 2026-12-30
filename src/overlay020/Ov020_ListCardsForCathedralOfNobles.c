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
    u8 pad0[0xc];
    u32 unkc;
    u32 unk10;
    u8 pad14[4];
    u32 unk18;
    u8 pad1c[0x13c];
    UnkCard unk158[80];
    UnkCard unk298[80];
    UnkCard unk3d8[1];
    u8 pad3dc[0x3f0];
} UnkPlayer;

extern Unk_Player data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_Player data_ov020_0228105c[];
extern Unk_Player data_ov020_02281064[];

extern int Card_IsMonster(int id);
extern int func_ov020_021c9d80(int player, int cardId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int func_0202ab44(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForCathedralOfNobles(int player) {
    u32 i;

    i = 0;
    if (data_ov020_02281058[player & 1].unk0 > i) {
        do {
            int id = data_ov020_0228104c[player & 1].unk158[i].id;


            if (Card_IsMonster(id) != 0 && func_ov020_021c9d80(player, (u16)id) != 0) {
                func_ov020_022222b8(player, 0xb, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unkc);
    }
    i = 0;
    if (data_ov020_0228105c[player & 1].unk0 > i) {
        do {
            int id = data_ov020_0228104c[player & 1].unk298[i].id;


            if (Card_IsMonster(id) != 0 && func_ov020_021c9d80(player, (u16)id) != 0 &&
                    Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                            data_ov020_0228104c[player & 1].unk298[i].unk0_22 * 2 +
                            data_ov020_0228104c[player & 1].unk298[i].unk0_13) == 0) {
                func_ov020_022222b8(player, 0xd, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
    i = 0;
    if (data_ov020_02281064[player & 1].unk0 > i) {
        do {
            if (func_0202ab44(data_ov020_0228104c[player & 1].unk3d8[i].id) != 0) {
                func_ov020_022222b8(player, 0xc, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk18);
    }
}
