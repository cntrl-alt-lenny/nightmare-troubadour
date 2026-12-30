typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x298];
    Ov020CardWord unk298[1];
    u8 pad29c[0x530];
} UnkPlayer;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_Player data_ov020_0228105c[];
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021bf674(int player);
extern void Ov020_RequestShowSelection(int player, int effectId, int selection);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void func_ov020_021dadcc(int player);
extern void func_ov020_021d4550(int player);
extern int Card_IsMonster(int id);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern u32 Card_GetLevel(int id);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int func_0202af8c(int card);
extern int func_0202ab44(int id);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveReasoning(Ov020Effect *effect) {
    char message[0x100];
    char number[0x80];
    int player;
    Ov020CardWord *card;
    int owner;
    int id;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (data_ov020_0228105c[effect->player & 1].unk0 == 0) {
            return 0;
        }
        if (func_ov020_021bf674(effect->player) == 0) {
            return 0x64;
        }
        Ov020_RequestShowSelection(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        data_ov020_02280274.unk4a4 = data_ov020_02282a4c.unk6c;
        /* A format below 0x10000 is a dialog text number. */
        Ov020_FormatDialogNumber(number, (const char *)0x130, data_ov020_02282a4c.unk6c);
        Ov020_FormatText(message, 0x108, number);
        func_ov020_021b8a00(effect->player, (int)message);
        return 0x7e;
    case 0x7e:
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        player = effect->player;
        if (data_ov020_0228105c[player & 1].unk0 != 0) {
            card = data_ov020_0228104c[player & 1].unk298;
            id = card->id;
            owner = card->player;
            func_ov020_021ddb08(player, id);
            if (!Ov020_IsCardVisible(player, 0xd, 0)) {
                func_ov020_021dadcc(player);
            }
            func_ov020_021d4550(player);
            if (!Card_IsMonster(id)) {
                Ov020_SendDeckTopToGrave(player, 1, 0);
                return 0x7d;
            }
            if (data_ov020_02280274.unk4a4 == Card_GetLevel(id)) {
                Ov020_SendDeckTopToGrave(player, 1, 0);
            } else if (Ov020_CountFreeMonsterZones(effect->player) && Ov020_CanSpecialSummon(effect->player) &&
                       !func_0202af8c(id) && func_0202ab44(id)) {
                func_ov020_022410f8(owner, card, 1, 0);
            } else {
                Ov020_SendDeckTopToGrave(player, 1, 0);
            }
        }
        return 0x7c;
    case 0x7c:
        Ov020_EndEventGroup();
        return 0;
    case 0x64:
        func_ov020_021b8a00(effect->player, 0xd);
        return 0x63;
    case 0x63:
        func_ov020_02238da8(1 - effect->player);
        return 0x62;
    case 0x62:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
