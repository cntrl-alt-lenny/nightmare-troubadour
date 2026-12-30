typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x158];
    UnkCard hand[0x19d];
} UnkPlayer;

typedef union {
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 slot : 4;
        u32 unk0_13 : 1;
        u32 unk0_14 : 1;
        u32 unk0_15 : 1;
        u32 unk0_16 : 16;
    };
    u32 raw;
} SummonEvent;

typedef struct {
    UnkPlayer players[2];
} Unk_0228104c;

extern Unk_0228104c data_ov020_0228104c;

extern int Ov020_FindFreeSpellZone(int player);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void Ov020_PayChainEnergyCost(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02220e5c(int event, u32 details);

int func_ov020_021daf00(int player, int idx, int flag) {
    SummonEvent out;
    int r = Ov020_FindFreeSpellZone(player);
    int id;

    id = data_ov020_0228104c.players[player & 1].hand[idx].id;
    if (Card_GetType(id) == 0x16 && Card_GetIcon(id) == 2) {
        if (func_ov020_021ca8b8(player, 10)->unk0 != 0) {
            Ov020_DestroySlotBySourceId(player, 10, 0, 0);
        }
        r = 10;
    }
    Ov020_PayChainEnergyCost(player);
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x4e), (u16)id,
        (u16)((u8)(data_ov020_0228104c.players[player & 1].hand[idx].player +
            data_ov020_0228104c.players[player & 1].hand[idx].index * 2) | ((u8)r << 8)),
        (u16)(flag & 0xff));
    if (flag == 0) {
        out.copy = data_ov020_0228104c.players[player & 1].hand[idx].player +
            data_ov020_0228104c.players[player & 1].hand[idx].index * 2;
        out.player = player;
        out.slot = idx;
        out.unk0_13 = 0;
        out.unk0_14 = 0;
        out.unk0_15 = 0;
        func_ov020_02220e5c(10, out.raw);
    }
    return r;
}
