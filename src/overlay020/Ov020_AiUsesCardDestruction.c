typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount gOv020_HandCounts[];
extern int Ov020_AiFindExchangeCard(int player);
extern int func_ov020_021c45c8(int player, int cardId);

int Ov020_AiUsesCardDestruction(Ov020Effect *effect) {
    if (gOv020_HandCounts[(1 - effect->player) & 1].unk0 < 2) {
        return 0;
    }
    if (Ov020_AiFindExchangeCard(1 - effect->player) >= 0) {
        return 1;
    }
    return func_ov020_021c45c8(effect->player, 0x1306) != 0;
}
