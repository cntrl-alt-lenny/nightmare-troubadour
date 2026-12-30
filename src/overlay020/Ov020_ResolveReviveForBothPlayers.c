typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 2;
    u16 negated : 1;
    u16 unk6;
    u16 unk8[2];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4A0;
    int unk4A4;
    int unk4A8;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x414];
    Ov020CardWord unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern Unk_0228204c data_ov020_0228204c;
extern UnkState gOv020_Chain;
extern UnkPlayer gOv020_Duel[];
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Card_IsSpecialSummonOnly(int card);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveReviveForBothPlayers(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = data_ov020_0228204c.turnPlayer ^ gOv020_Chain.unk4A4;
    int canSummon;
    int graveIndex;
    Ov020CardWord *card;

    if (effect->negated) {
        return 0;
    }
    switch (gOv020_Chain.unk4A0) {
    case 0x80:
        gOv020_Chain.unk4A4 = 0;
        canSummon = Ov020_CanSpecialSummon(0);
        gOv020_Chain.unk4A8 = canSummon | (Ov020_CanSpecialSummon(1) << 1);
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov020_CountFreeMonsterZones(player) != 0 &&
                ((gOv020_Chain.unk4A8 >> player) & 1) && effect->unk8[player] != 0) {
            graveIndex = Ov020_FindInGrave(player, effect->unk8[player]);
            if (graveIndex >= 0 && Ov020_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
                card = &gOv020_Duel[player & 1].unk414[graveIndex];
                switch (effect->id) {
                case 0x133b:
                    Ov020_StartSpecialSummonAskPosition(player, card, Card_IsSpecialSummonOnly(card->id) != 0, 0x20);
                    break;
                case 0x1365:
                    func_ov020_02241118(player, card, 0, 1, 0x20);
                    break;
                }
            }
        }
        return 0x7e;
    case 0x7e:
        gOv020_Chain.unk4A4++;
        return gOv020_Chain.unk4A4 >= 2 ? 0x64 : 0x7f;
    case 0x64:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
