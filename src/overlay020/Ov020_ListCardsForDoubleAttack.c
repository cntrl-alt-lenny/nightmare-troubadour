typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard hand[0x19d];
} UnkPlayer;

typedef struct {
    u8 pad0[0xc];
    u16 unkC;
} Ov020Effect;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
} UnkState;

extern UnkPlayer data_ov020_0228104c[];
extern UnkState data_ov020_02280274;

extern int Card_IsMonster(int id);
extern int func_ov020_021c6078(int player, int card);
extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);
extern void func_ov020_022222b8(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForDoubleAttack(int player, int unused, int handIndex) {
    if (Card_IsMonster(data_ov020_0228104c[player & 1].hand[handIndex].id) == 0) {
        return;
    }
    data_ov020_02280274.unk484->unkC = func_ov020_021c6078(player,
            data_ov020_0228104c[player & 1].hand[handIndex].player +
            data_ov020_0228104c[player & 1].hand[handIndex].index * 2);
    if (Ov020_CountFittingSlotsOf(data_ov020_02280274.unk484, player) == 0) {
        return;
    }
    func_ov020_022222b8(player, 11, handIndex);
}
