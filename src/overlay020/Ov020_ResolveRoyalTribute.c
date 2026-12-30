typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_Card;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    char pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

typedef struct {
    u32 count;
    char pad4[0x7c8];
} UnkCount;

typedef struct {
    char pad0[0xc];
    u32 handCount;
    char pad10[0x148];
    Unk_Card hand[1];
    char pad15c[0x670];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern void Ov020_QueueSetHandOpen(int player, int open);
extern int Card_IsMonster(int id);
extern void func_ov020_021d4d9c(int player, Unk_Card *card, int a);

int Ov020_ResolveRoyalTribute(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        Ov020_QueueSetHandOpen(effect->player, 1);
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        data_ov020_02280274.unk4a4 = 0;
        return 0x7f;
    case 0x7f: {
        u32 i;
        int player = data_ov020_0228204c.turnPlayer ^ data_ov020_02280274.unk4a4;

        i = 0;
        if (i < data_ov020_02281058[player & 1].count) {
            do {
                if (Card_IsMonster(data_ov020_0228104c[player & 1].hand[i].id)) {
                    func_ov020_021d4d9c(player, &data_ov020_0228104c[player & 1].hand[i],
                                        player != effect->player ? 1 : 0);
                }
                i++;
            } while (i < data_ov020_0228104c[player & 1].handCount);
        }
        data_ov020_02280274.unk4a4++;
        return data_ov020_02280274.unk4a4 < 2 ? 0x7f : 0x7e;
    }
    case 0x7e:
        Ov020_QueueSetHandOpen(effect->player, 0);
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
