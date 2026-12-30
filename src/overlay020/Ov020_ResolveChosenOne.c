typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
    u16 unk6_0 : 3;
    u16 unk6_3 : 13;
    u16 unk8[3];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0xa34];
    int unka34;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CanActivateSummonOneWithTwoNonMonsters(Ov020Effect *effect, void *context);
extern void func_ov020_021b8a00(int player, int text);
extern int func_ov020_0220e444(int player, int slot, int index);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021d45b4(int player, int area, int value);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void func_ov020_0222c570(int (*filter)(int player, int slot, int index));
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void func_ov020_02238c94(int player, int id, u16 *choices, int count);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern UnkCard *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_021d4d9c(int player, UnkCard *card, int a);
extern int Card_IsMonster(int id);
extern void func_ov020_022410f8(int player, UnkCard *card, int arg2, u32 arg3);

int Ov020_ResolveChosenOne(Ov020Effect *effect, void *context) {
    int i;
    int index;
    u16 swap;
    UnkCard *card;

    if (effect->unk4_2) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CanActivateSummonOneWithTwoNonMonsters(effect, context) == 0) {
            return 0;
        }
        effect->unk6_0 = 0;
        func_ov020_021b8a00(effect->player, 0x49);
        func_ov020_0222c5a4(func_ov020_0220e444);
        return 0x7f;
    case 0x7f:
        if (func_ov020_0222c4dc() == 0) {
            return 0x80;
        }
        index = data_ov020_0228204c.unka34;
        card = data_ov020_0228104c[effect->player & 1].unk158;
        func_ov020_021d45b4(effect->player, 0xb, card[index].unk0_22 * 2 + card[index].unk0_13);
        effect->unk8[effect->unk6_0] = index;
        effect->unk6_0++;
        return 0x7e;
    case 0x7e: {
        char text[0x100];

        /* the format is a text number here, not an address */
        Ov020_FormatDialogNumber(text, (const char *)0x4b, 2);
        func_ov020_021b8a00(effect->player, (int)text);
        func_ov020_0222c5a4(func_ov020_0220e444);
        return 0x7d;
    }
    case 0x7d:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7e;
        }
        index = data_ov020_0228204c.unka34;
        card = data_ov020_0228104c[effect->player & 1].unk158;
        func_ov020_021d45b4(effect->player, 0xb, card[index].unk0_22 * 2 + card[index].unk0_13);
        effect->unk8[effect->unk6_0] = index;
        effect->unk6_0++;
        return 0x7c;
    case 0x7c:
        func_ov020_0222c570(func_ov020_0220e444);
        return 0x7b;
    case 0x7b:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7c;
        }
        index = data_ov020_0228204c.unka34;
        card = data_ov020_0228104c[effect->player & 1].unk158;
        func_ov020_021d45b4(effect->player, 0xb, card[index].unk0_22 * 2 + card[index].unk0_13);
        effect->unk8[effect->unk6_0] = index;
        effect->unk6_0++;
        return 0x7a;
    case 0x7a:
        for (i = 2; i > 0; i--) {
            index = Ov020_Random(i + 1);
            swap = effect->unk8[index];
            effect->unk8[index] = effect->unk8[i];
            effect->unk8[i] = swap;
        }
        func_ov020_02238c94(1 - effect->player, effect->id, effect->unk8, 3);
        return 0x79;
    case 0x79:
        for (i = 0; i < 3; i++) {
            if (data_ov020_02282a4c.unk6c == Ov020_GetRawCardIdAt(effect->player, 0xb, effect->unk8[i])) {
                data_ov020_02280274.unk4a4 = i;
                break;
            }
        }
        card = data_ov020_0228104c[effect->player & 1].unk158;
        index = effect->unk8[data_ov020_02280274.unk4a4];
        func_ov020_021d45b4(effect->player, 0xb, card[index].unk0_22 * 2 + card[index].unk0_13);
        return 0x78;
    case 0x78: {
        char text[0x100];

        Ov020_FormatText(text, 0x108,
                Card_GetName(Ov020_GetRawCardIdAt(effect->player, 0xb,
                        effect->unk8[data_ov020_02280274.unk4a4])));
        func_ov020_021b8a00(effect->player, (int)text);
        return 0x77;
    }
    case 0x77:
        for (i = 0; i < 3; i++) {
            if (i != data_ov020_02280274.unk4a4) {
                func_ov020_021d4d9c(effect->player, Ov020_GetCardWord(effect->player, 0xb, effect->unk8[i]), 0);
                effect->unk8[data_ov020_02280274.unk4a4] -=
                        effect->unk8[data_ov020_02280274.unk4a4] > effect->unk8[i] ? 1 : 0;
            }
        }
        return 0x76;
    case 0x76:
        card = Ov020_GetCardWord(effect->player, 0xb, effect->unk8[data_ov020_02280274.unk4a4]);
        if (Card_IsMonster(card->id)) {
            func_ov020_022410f8(effect->player, card, 1, 0);
        } else {
            func_ov020_021d4d9c(effect->player, card, 0);
        }
        return 0;
    }
    return 0;
}
