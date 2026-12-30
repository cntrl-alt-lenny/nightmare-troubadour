typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xa58];
    int unka58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern int gOv020_PlayerTypes[];
extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);

int func_ov020_0223bb48(int player, int card, int filter) {
    Ov020CardWord *chosen;

    switch (data_ov020_0228204c.unka58) {
    case 0:
        if (gOv020_PlayerTypes[player] == 1) {
            Ov020_AiChooseOneListCard(player, card, filter);
            chosen = Ov020_GetChosenListCard();
            data_ov020_02282a4c.unk6c = Ov020_GetChosenListCard()->index * 2 + chosen->player;
            return 1;
        }
        switch (card) {
        case 0x133b:
        case 0x1488:
            func_ov020_021b8a00(player, 0xf0);
            break;
        case 0x1365:
            func_ov020_021b8a00(player, 0xef);
            break;
        default:
            return 1;
        }
        data_ov020_0228204c.unka58++;
        return 0;
    case 1:
        func_ov020_021b9ef0(player, 6, card, filter);
        data_ov020_0228204c.unka58++;
        return 0;
    default:
        chosen = Ov020_GetChosenListCard();
        data_ov020_02282a4c.unk6c = Ov020_GetChosenListCard()->index * 2 + chosen->player;
        return 1;
    }
}
