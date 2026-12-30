typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x148];
    UnkCard unk158[0x19d];
} UnkPlayer;

extern UnkCount gOv020_HandCounts[];
extern UnkPlayer gOv020_Duel[];

int func_ov020_021c5f0c(int player, u32 cardId) {
    u32 i = 0;

    if (i < gOv020_HandCounts[player & 1].unk0) {
        do {
            if (gOv020_Duel[player & 1].unk158[i].id == cardId) {
                return i;
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unkC);
    }
    return -1;
}
