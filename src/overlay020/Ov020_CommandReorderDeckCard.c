typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

extern UnkCommandQueue gOv020_CommandQueue;
extern u32 Ov020_FindCard(u32 copy);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int Ov020_RemoveDeckCardByWord(int player, const Ov020CardWord *card);
extern void Ov020_PutOnBottomOfDeck(int player, const Ov020CardWord *card);
extern void Ov020_PutOnTopOfDeck(int player, const Ov020CardWord *card);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_CommandReorderDeckCard(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int expectedArea = gOv020_CommandQueue.unk2;
    int copy = gOv020_CommandQueue.unk4;
    int bottom = gOv020_CommandQueue.unk6;
    u32 location = Ov020_FindCard(copy);
    int area = ((u16)location >> 8) & 0xff;

    if ((u8)area == expectedArea) {
        Ov020CardWord card = *Ov020_GetCardWord(location & 0xff, (u8)area, (u16)(location >> 16));

        Ov020_RemoveDeckCardByWord(player, &card);
        if (bottom != 0) {
            Ov020_PutOnBottomOfDeck(player, &card);
        } else {
            Ov020_PutOnTopOfDeck(player, &card);
        }
        Ov020_StartScreenCommand(0x14, player, 13, 0);
    }
    gOv020_CommandQueue.unk80c = 0;
}
