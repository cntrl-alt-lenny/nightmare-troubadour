typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord unk158[80];
    u8 pad298[0x7cc - 0x298];
} UnkPlayer;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_GetFittingSlots(Ov020Effect *effect);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_RemoveSlotsFromPlay(Ov020Effect *effect, int mask, int flags);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_HasSameName(int first, int second);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_021d5140(int player, Ov020CardWord *card, int flags);
extern void func_ov020_021dbb48(int player, u16 cardId, int all, int opposing);
extern int Card_IsRitualMonster(int id);
extern void Ov020_EndEventGroup(void);
extern void Ov020_QueueWait(int threshold);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveChainDisappearance(Ov020Effect *effect) {
    int player, slot, i;
    int handIndex;
    int shuffle = 0;
    int other = 1 - effect->player;
    int mask = Ov020_GetFittingSlots(effect);
    UnkPlayer *otherState;

    Ov020_BeginEventGroup();
    Ov020_RemoveSlotsFromPlay(effect, mask, 0);
    otherState = &data_ov020_0228104c[other & 1];
    for (i = 0; i < 2; i++) {
        player = data_ov020_0228204c.turnPlayer ^ i;
        for (slot = 0; slot <= 10; slot++) {
            if (mask & (1 << (player * 16 + slot))) {
                int id = func_ov020_021ca8b8(player, slot)->card.id;

                for (handIndex = otherState->unkC - 1; handIndex >= 0; handIndex--) {
                    if (Card_HasSameName(otherState->unk158[handIndex].id, id)) {
                        Ov020CardWord *card = Ov020_GetCardWord(other, 0xb, handIndex);

                        func_ov020_021d5140(other, card, other != effect->player ? 1 : 0);
                    }
                }
                func_ov020_021dbb48(other, id, 1, other != effect->player ? 1 : 0);
                if (Card_IsRitualMonster(id) == 0) {
                    shuffle = 1;
                }
            }
        }
    }
    Ov020_EndEventGroup();
    if (shuffle) {
        Ov020_QueueWait(15);
        Ov020_QueueDeckShuffle(other);
    }
    return 0;
}
