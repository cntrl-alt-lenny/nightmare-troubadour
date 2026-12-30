typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState gOv020_Chain;
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int func_ov020_021d46c0(int player, Ov020CardWord *card);
extern int Ov020_ReturnGraveCardToHandOrExtra(Ov020Effect *effect, int player, Ov020CardWord *card);

int Ov020_ResolveDarkScorpionMeanaeTheThorn(Ov020Effect *effect) {
    int option = effect->targets[2];

    switch (gOv020_Chain.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, option) == 0) {
            if (option == 1) {
                Ov020_ShowPrompt(effect->player, 0x15);
            }
            return 0;
        }
        Ov020_OpenCardList(effect->player, 6, effect->id, option);
        return 0x7f;
    case 0x7f:
        if (option == 1) {
            func_ov020_021d46c0(effect->player, Ov020_GetChosenListCard());
        } else {
            Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player, Ov020_GetChosenListCard());
        }
        return 0;
    }
    return 0;
}
