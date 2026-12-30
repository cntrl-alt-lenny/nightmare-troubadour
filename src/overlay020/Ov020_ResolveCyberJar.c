typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 targets[4];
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
    int unk4a8;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x298];
    Ov020CardWord unk298[1];
    u8 pad29c[0x530];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_Player data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];
extern Ov020CardWord data_ov020_0228072c;

extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern int func_ov020_021d7084(Ov020Effect *effect, int battleSide);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_QueueWait(int threshold);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void func_ov020_021dadcc(int player);
extern void func_ov020_021d4550(int player);
extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int func_0202af8c(int card);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_0202ab44(int id);
extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern int Ov020_FindFreeMonsterZone(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021d4470(int player, u32 mask);
extern void func_ov020_021dad3c(int player);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveCyberJar(Ov020Effect *effect) {
    int i;
    int side;
    u16 id;
    Ov020CardWord *card;
    int player;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        Ov020_DestroySlots(effect, 0x1f001f);
        if (effect->event == 0x15) {
            func_ov020_021d7084(effect, 0);
            func_ov020_021d7084(effect, 1);
        }
        return 0x7f;
    case 0x7f:
        data_ov020_02280274.unk4a4 = data_ov020_0228204c.unk9b0;
        data_ov020_02280274.unk4a8 = 5;
        effect->targets[0] = effect->targets[1] = 0;
        effect->targets[2] = Ov020_CanSpecialSummon(0);
        effect->targets[3] = Ov020_CanSpecialSummon(1);
        Ov020_QueueWait(30);
        Ov020_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        player = data_ov020_02280274.unk4a4;
        if (data_ov020_0228105c[player & 1].unk0 != 0) {
            card = data_ov020_0228104c[player & 1].unk298;
            id = card->id;
            side = card->player;
            func_ov020_021ddb08(player, id);
            if (!Ov020_IsCardVisible(player, 0xd, 0)) {
                func_ov020_021dadcc(player);
            }
            func_ov020_021d4550(player);
            if (Card_IsMonster(id) && (int)Card_GetLevel(id) < 5 && !func_0202af8c(id)) {
                if (Ov020_CountFreeMonsterZones(side) > 0 && func_0202ab44(id) &&
                    effect->targets[side + 2] != 0) {
                    func_ov020_021be670(&data_ov020_0228072c, card);
                    return 0x7d;
                }
                Ov020_SendDeckTopToGrave(player, 1, 0);
                return 0x7a;
            }
            return 0x7c;
        }
        return 0x7a;
    case 0x7d:
        side = data_ov020_0228072c.player;
        func_ov020_022410f8(side, &data_ov020_0228072c, 0, 0);
        effect->targets[side] |= 1 << Ov020_FindFreeMonsterZone(side);
        return 0x7a;
    case 0x7c:
        Ov020_QueueCommand((data_ov020_02280274.unk4a4 ? 0x8000 : 0) | 0x53, 1, 1, 0);
        return 0x7a;
    case 0x7a:
        if (--data_ov020_02280274.unk4a8 > 0) {
            return 0x7e;
        }
        data_ov020_02280274.unk4a4 = 1 - data_ov020_02280274.unk4a4;
        data_ov020_02280274.unk4a8 = 5;
        return data_ov020_02280274.unk4a4 != data_ov020_0228204c.unk9b0 ? 0x7e : 0x78;
    case 0x78:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.unk9b0 ^ i;
            func_ov020_021d4470(player, effect->targets[player]);
        }
        for (i = 0; i < 2; i++) {
            func_ov020_021dad3c(data_ov020_0228204c.unk9b0 ^ i);
        }
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
