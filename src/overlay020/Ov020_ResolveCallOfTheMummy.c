typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x148];
    UnkCard unk158[0x19d];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa34];
    int unka34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountMonsters(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_02207728(int player, int slot, int index);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern char *Card_GetTypeName(int type);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int func_ov020_0222c4dc(void);
extern void func_ov020_022410f8(int player, UnkCard *card, int arg2, u32 arg3);

int Ov020_ResolveCallOfTheMummy(Ov020Effect *effect, struct Ov020Effect *previous) {
    char text[0x100];
    u32 i;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountMonsters(effect->player) != 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        i = 0;
        if (data_ov020_02281058[effect->player & 1].unk0 > i) {
            do {
                if (func_ov020_02207728(effect->player, 11, i) != 0) {
                    if (gOv020_PlayerTypes[effect->player] == 1) {
                        func_ov020_0224dcf4(effect->player, effect->id, func_ov020_02207728);
                    } else {
                        Ov020_FormatText(text, 0x24, Card_GetTypeName(2));
                        func_ov020_021b8a00(effect->player, (int)text);
                        func_ov020_0222c5a4(func_ov020_02207728);
                    }
                    return 0x7f;
                }
                i++;
            } while (i < data_ov020_0228104c[effect->player & 1].unkC);
        }
        return 0;
    case 0x7f:
        if (func_ov020_0222c4dc() == 0) {
            return 0x80;
        }
        data_ov020_02280274.unk4a4 = data_ov020_0228204c.unka34;
        return 0x7e;
    case 0x7e:
        func_ov020_022410f8(effect->player,
                &data_ov020_0228104c[effect->player & 1].unk158[data_ov020_02280274.unk4a4], 1, 0);
        return 0;
    }
    return 0;
}
