typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int mode;
    int chosen;
    u32 count;
    u8 pad10[0x200];
    u16 areaAndOrder[1];
} Ov020CardList;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

extern Ov020CardList gOv020_CardList;
extern Ov020CardWord gOv020_CardListCards[];
extern Ov020DuelInfo gOv020_DuelInfo;

extern int Ov020_IsCardVisible(int player, int loc, int idx);

int func_ov020_021b9da4(int index) {
    int player = gOv020_CardListCards[index].player;

    if (gOv020_CardList.mode == 4 && player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        if (Ov020_IsCardVisible(player, 15, index) == 0) {
            return 0;
        }
    }
    if (gOv020_CardList.mode == 0x49) {
        return 0;
    }
    return gOv020_CardListCards[index].id;
}
