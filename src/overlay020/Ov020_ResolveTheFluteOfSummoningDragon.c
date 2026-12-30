typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
    int unk4a8;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
    u8 padA08[0xa34 - 0xa08];
    int unkA34;
} Unk_0228204c;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x158 - 0x10];
    UnkCard hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CanActivateTheFluteOfSummoningDragon(Ov020Effect *effect, Ov020Effect *context);
extern int func_ov020_022036a8(int player, int slot, int index);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int func_ov020_0222c4dc(void);
extern void func_ov020_022410f8(int player, UnkCard *card, int arg2, u32 arg3);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveTheFluteOfSummoningDragon(Ov020Effect *effect) {
    char text[0x100];
    u32 i;

    if (effect->unk4_2) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        data_ov020_02280274.unk4a4 = 0;
        data_ov020_02280274.unk4a0--;
        Ov020_BeginEventGroup();
        /* fall through */
    case 0x7f:
        if (Ov020_CanActivateTheFluteOfSummoningDragon(effect, 0)) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                i = 0;
                if (i < data_ov020_02281058[effect->player & 1].unk0) {
                    do {
                        if (func_ov020_022036a8(effect->player, 0xb, i)) {
                            data_ov020_02280274.unk4a8 = i;
                            data_ov020_0228204c.unkA04 = 1;
                            return 0x7c;
                        }
                        i++;
                    } while (i < data_ov020_0228104c[effect->player & 1].handCount);
                }
                data_ov020_0228204c.unkA04 = 0;
            } else if (data_ov020_02280274.unk4a4 == 0) {
                /* a message number is accepted in place of the replacement text */
                Ov020_FormatText(text, 0x24, (const char *)0x1f5);
                func_ov020_021b8a00(effect->player, (int)text);
                data_ov020_0228204c.unkA04 = 1;
            } else {
                Ov020_AskYesNo(0x23);
            }
            return 0x7e;
        }
        return 0x64;
    case 0x7e:
        if (data_ov020_0228204c.unkA04 == 0) {
            return 0x64;
        }
        func_ov020_0222c5a4(func_ov020_022036a8);
        return 0x7d;
    case 0x7d:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7f;
        }
        data_ov020_02280274.unk4a8 = data_ov020_0228204c.unkA34;
        return 0x7c;
    case 0x7c:
        func_ov020_022410f8(effect->player,
                &data_ov020_0228104c[effect->player & 1].hand[data_ov020_02280274.unk4a8], 1, 0);
        data_ov020_02280274.unk4a4++;
        return data_ov020_02280274.unk4a4 >= 2 ? 0x64 : 0x7f;
    case 0x64:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
