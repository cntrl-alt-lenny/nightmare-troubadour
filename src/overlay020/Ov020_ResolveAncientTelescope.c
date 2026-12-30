typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    int deckCount;
    char pad4[0x7c8];
} Ov020Player;

extern Ov020Player gOv020_Duel_DeckCount[];
extern int gOv020_PlayerTypes[];
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);

int Ov020_ResolveAncientTelescope(Ov020Effect *effect) {
    int player = effect->player;

    if (gOv020_Duel_DeckCount[(1 - player) & 1].deckCount != 0 && gOv020_PlayerTypes[player] != 1) {
        Ov020_OpenCardList(player, 5, effect->id, 0);
    }
    return 0;
}
