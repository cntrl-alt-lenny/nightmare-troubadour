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

extern Ov020Player data_ov020_0228105c[];
extern int gOv020_PlayerTypes[];
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);

int Ov020_ResolveAncientTelescope(Ov020Effect *effect) {
    int player = effect->player;

    if (data_ov020_0228105c[(1 - player) & 1].deckCount != 0 && gOv020_PlayerTypes[player] != 1) {
        func_ov020_021b9ef0(player, 5, effect->id, 0);
    }
    return 0;
}
