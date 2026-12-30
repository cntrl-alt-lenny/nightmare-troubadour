typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x284];
    UnkCard unk298[1];
    u8 pad29c[0x530];
} UnkPlayer;

extern Unk_Player data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];

extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern u32 Card_GetType(int id);
extern int func_0202ab44(int card);
extern int func_0202af8c(int card);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForMagiciansCircle(int player) {
    u32 i = 0;

    if (data_ov020_0228105c[player & 1].unk0 > i) {
        do {
            int id = data_ov020_0228104c[player & 1].unk298[i].id;

            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 2000 &&
                Card_GetType(id) == 0x12 && func_0202ab44(id) != 0 && func_0202af8c(id) == 0) {
                func_ov020_022222b8(player, 13, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
}
