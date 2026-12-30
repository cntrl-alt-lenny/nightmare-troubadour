typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[1];
    u8 pad15c[0x670];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int func_0202ab44(int card);
extern int func_0202af8c(int card);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForDinosaurHandSummon(int player, int unused, int index) {
    int id = data_ov020_0228104c[player & 1].unk158[index].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetType(id) != 9) {
        return;
    }
    if (func_0202af8c(id) != 0) {
        return;
    }
    if (func_0202ab44(id) == 0) {
        return;
    }
    func_ov020_022222b8(player, 11, index);
}
