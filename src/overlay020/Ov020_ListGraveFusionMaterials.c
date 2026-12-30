typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 2;
    u32 unk0_15 : 2;
    u32 unk0_17 : 15;
} UnkCard;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x3fc];
    UnkCard unk414[0xee];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer gOv020_Duel[];
extern UnkCount gOv020_Duel_GraveCount[];

extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListGraveFusionMaterials(int player) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].unk0 > i) {
        do {
            if (gOv020_Duel[player & 1].unk414[i].unk0_15 == 2) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk14);
    }
}
