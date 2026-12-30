typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
    u8 pad1c[0x3bc];
    UnkCard unk3d8[0xfd];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer gOv020_Duel[];
extern UnkCount gOv020_ExtraCounts[];

extern int func_0202ab44(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForDirectFusionSummons(int player) {
    u32 i = 0;

    if (gOv020_ExtraCounts[player & 1].unk0 > i) {
        do {
            if (func_0202ab44(gOv020_Duel[player & 1].unk3d8[i].id)) {
                Ov020_AddToCardList(player, 12, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk18);
    }
}
