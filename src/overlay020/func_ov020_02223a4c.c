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

extern int Card_IsMonster(int id);
extern int Ov020_CardHasAttribute(int id, int attribute);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void func_ov020_02223a4c(int player, int unused, int idx) {
    int id = gOv020_Duel[player & 1].unk158[idx].id;

    if (Card_IsMonster(id) != 0) {
        if (Ov020_CardHasAttribute(id, 3) != 0) {
            Ov020_AddToCardList(player, 11, idx);
        }
    }
}
