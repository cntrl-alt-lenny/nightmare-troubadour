typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x148];
    UnkCard unk158[1];
    u8 pad15C[0x670];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa04];
    int unka04;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_TryDestroyFirstTarget(Ov020Effect *effect);
extern int Ov020_FindFreeSpellZone(int player);
extern int Card_IsMonster(int id);
extern int func_ov020_021ca0fc(int player);
extern int Ov020_IsSpellTrapSetBlocked(int cardId);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_02238e58(int player, int effectId);
extern int func_ov020_021daf00(int player, int idx, int flag);

int Ov020_ResolveDustTornado(Ov020Effect *effect) {
    u32 i;
    int found;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        Ov020_TryDestroyFirstTarget(effect);
        return 0x7f;
    case 0x7f:
        if (data_ov020_02281058[effect->player & 1].count == 0) {
            return 0;
        }
        if (Ov020_FindFreeSpellZone(effect->player) == -1) {
            return 0;
        }
        found = 0;
        i = 0;
        if (i < data_ov020_02281058[effect->player & 1].count) {
            do {
                int id = data_ov020_0228104c[effect->player & 1].unk158[i].id;

                if (Card_IsMonster(id) == 0 && func_ov020_021ca0fc(effect->player) != 0
                        && Ov020_IsSpellTrapSetBlocked(id) == 0) {
                    found = 1;
                    break;
                }
                i++;
            } while (i < data_ov020_0228104c[effect->player & 1].unkC);
        }
        if (!found) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.unka04 = 0;
        } else {
            Ov020_AskYesNo(0x2d);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov020_0228204c.unka04 == 0) {
            return 0;
        }
        func_ov020_02238e58(effect->player, effect->id);
        return 0x7d;
    case 0x7d:
        func_ov020_021daf00(effect->player, data_ov020_02282a4c.unk6c, 0);
        return 0;
    }
    return 0;
}
