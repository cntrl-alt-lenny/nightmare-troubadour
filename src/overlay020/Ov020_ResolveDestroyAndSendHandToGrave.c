typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount gOv020_HandCounts[];
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);
extern int Ov020_GetFittingSlots(Ov020Effect *effect);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);

int Ov020_ResolveDestroyAndSendHandToGrave(Ov020Effect *effect) {
    int i;

    for (i = gOv020_HandCounts[(1 - effect->player) & 1].unk0 - 1; i >= 0; i--) {
        Ov020_DiscardHandCard(1 - effect->player, i, 1);
    }
    Ov020_DestroySlots(effect, Ov020_GetFittingSlots(effect));
    return 0;
}
