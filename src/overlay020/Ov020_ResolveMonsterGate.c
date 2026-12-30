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
    u32 unk0_14 : 18;
} Ov020CardWord;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    int unk0;
    char pad4[0x7c8];
} Unk_Player;

typedef struct {
    char pad0[0x298];
    Ov020CardWord unk298[1];
    char pad29c[0x530];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern Unk_Player data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void func_ov020_021dadcc(int player);
extern void func_ov020_021d4550(int player);
extern int Card_IsMonster(int id);
extern int func_0202af8c(int card);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int func_0202ab44(int id);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern void Ov020_EndEventGroup(void);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveMonsterGate(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (data_ov020_0228105c[effect->player & 1].unk0 == 0) {
            return 0;
        }
        return Ov020_CountListableCards(effect->player, effect->id, 0) ? 0x7e : 0x64;
    case 0x7e:
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d: {
        int player = effect->player;
        Ov020CardWord *card;
        int owner;
        int id;

        if (data_ov020_0228105c[player & 1].unk0 != 0) {
            card = data_ov020_0228104c[player & 1].unk298;
            id = card->id;
            owner = card->player;
            func_ov020_021ddb08(player, id);
            if (Ov020_IsCardVisible(player, 0xd, 0) == 0) {
                func_ov020_021dadcc(player);
            }
            func_ov020_021d4550(player);
            if (Card_IsMonster(id) != 0 && func_0202af8c(id) == 0) {
                if (Ov020_CountFreeMonsterZones(effect->player) != 0
                    && Ov020_CanSpecialSummon(effect->player) != 0
                    && func_0202ab44(id) != 0) {
                    func_ov020_022410f8(owner, card, 1, 0);
                } else {
                    Ov020_SendDeckTopToGrave(player, 1, 0);
                }
            } else {
                Ov020_SendDeckTopToGrave(player, 1, 0);
                return 0x7d;
            }
        }
        return 0x7c;
    }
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
    default:
        return 0;
    }
}
