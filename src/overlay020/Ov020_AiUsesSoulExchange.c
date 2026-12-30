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
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int func_ov020_021c3768(int player, int slotPlayer, int slot);
extern int Ov020_AiWantsOpponentForTribute(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_AiUsesSoulExchange(Ov020Effect *effect, Ov020Effect *previous) {
    int i;

    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->unk0 != 0) {
            if (func_ov020_021c3768(effect->player, 1 - effect->player, i) != 0) {
                return 0;
            }
        }
    }
    return Ov020_AiWantsOpponentForTribute(effect, previous);
}
