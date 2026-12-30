typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int player;
    int mode;
    int unk8;
    u32 count;
} Ov020CardList;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 marked : 1;
    u32 unk0_15 : 17;
} Ov020CardWord;

extern Ov020CardList gOv020_CardList;
extern Ov020CardWord gOv020_CardListCards[];
extern u16 gOv020_CardListAreas[];
extern int gOv020_PlayerTypes[];
extern void Ov020_ClearDuelBytes(void *dst, int size);
extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern int func_ov020_0224541c(int player, int card, int filter, int limit);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_OpenCardList(int player, int mode, int card, int filter) {
    gOv020_CardList.player = player;
    gOv020_CardList.mode = mode;
    gOv020_CardList.unk8 = 0;
    Ov020_ClearDuelBytes(gOv020_CardListCards, 0x200);
    Ov020_ClearDuelBytes(gOv020_CardListAreas, 0x100);
    if (mode >= 6 && gOv020_PlayerTypes[player] == 1) {
        if (mode == 6 || mode == 0x49) {
            Ov020_AiChooseOneListCard(player, (u16)card, (u16)filter);
        } else if (mode > 6 && mode <= 0x26) {
            func_ov020_0224541c(player, (u16)card, (u16)filter, mode - 6);
        } else if (mode > 0x27 && mode <= 0x47) {
            func_ov020_0224541c(player, (u16)card, (u16)filter, mode - 0x27);
        }
    } else {
        Ov020_CountListableCards(player, card, filter);
        Ov020_StartScreenCommand(0x32, player, mode, 0);
    }
}
