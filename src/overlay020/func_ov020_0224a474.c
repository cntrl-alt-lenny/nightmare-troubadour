typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[1];
    u8 pad15C[0x670];
} UnkPlayer;

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
} Unk_02280674;

typedef struct {
    u16 player : 1;
    u16 unk0_1 : 15;
    u8 pad2[0x16];
} UnkLinkLocation;

typedef struct {
    u8 pad0[0x300];
    Ov020Effect links[1];
} UnkState;

typedef struct {
    u8 pad0[0xa28];
    int unkA28;
} Unk_0228204c;

extern Unk_02280674 data_ov020_02280674;
extern UnkLinkLocation data_ov020_02280576[];
extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];

extern int Card_IsMonster(int id);
extern int Ov020_IsCardNegatedByField(int player, int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021efeb0(Ov020Effect *effect, Ov020Effect *other);
extern int func_ov020_021efb00(Ov020Effect *effect, Ov020Effect *other);
extern int func_ov020_021ee094(Ov020Effect *self);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern int func_ov020_021c5f0c(int player, u32 cardId);
extern int func_ov020_02244768(int player);

int func_ov020_0224a474(int player, const CardFunctionEntry *entry, Ov020Effect *previous) {
    int slot;
    int id = entry->card;
    int i;
    int index;

    for (i = 0; i < data_ov020_02280674.unk80; i++) {
        if (player == data_ov020_02280576[i].player && id == data_ov020_02280274.links[i].id) {
            return 0;
        }
    }
    if (!Card_IsMonster(id) && Ov020_IsCardNegatedByField(player, id)) {
        return 0;
    }
    for (slot = 0; slot <= 10; slot++) {
        if (id == func_ov020_021ca8b8(player, slot)->id) {
            Ov020Effect card = {0};
            int valid;

            card.id = (u16)id;
            card.player = (u16)player;
            card.slot = (u16)slot;
            card.copy = (u16)(func_ov020_021ca8b8(player, slot)->player +
                func_ov020_021ca8b8(player, slot)->index * 2);
            if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
                valid = func_ov020_021efeb0(&card, previous);
            } else {
                valid = func_ov020_021efb00(&card, previous);
            }
            if (valid && !func_ov020_021ee094(&card) && entry->function(&card, previous)) {
                data_ov020_0228204c.unkA28 = player;
                func_ov020_0222c098(player, slot, 0, 3);
                return 1;
            }
        }
    }
    index = func_ov020_021c5f0c(player, entry->card);
    if (index >= 0 && func_ov020_02244768(player)) {
        Ov020Effect card = {0};

        card.id = id;
        card.player = (u16)player;
        card.slot = 11;
        card.copy = (u16)(data_ov020_0228104c[player & 1].hand[index].player +
            data_ov020_0228104c[player & 1].hand[index].index * 2);
        if (func_ov020_021efb00(&card, previous) && entry->function(&card, previous)) {
            data_ov020_0228204c.unkA28 = player;
            func_ov020_0222c098(player, 11, index, 3);
            return 1;
        }
    }
    return 0;
}
