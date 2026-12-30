typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[0x19d];
} UnkPlayer;

extern UnkPlayer gOv020_Duel[];

extern u32 Card_GetType(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202ab44(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void func_ov020_02226a18(int player, int unused, int idx) {
    int id = gOv020_Duel[player & 1].unk158[idx].id;

    if (Card_GetType(id) != 10) {
        return;
    }
    if (Card_IsSpecialSummonOnly(id)) {
        return;
    }
    if (!func_0202ab44(id)) {
        return;
    }
    Ov020_AddToCardList(player, 11, idx);
}
