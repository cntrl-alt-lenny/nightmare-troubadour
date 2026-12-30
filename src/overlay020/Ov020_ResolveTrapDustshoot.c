typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState gOv020_Chain;
extern UnkCount gOv020_HandCounts[];
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountMonstersInHand(int player);
extern void Ov020_RequestChooseOtherHandCard(int player, int effectId, int value);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void Ov020_QueueMoveCopyHandToDeck(int player, int index, int onTop);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_ShowPrompt(int player, int text);

int Ov020_ResolveTrapDustshoot(Ov020Effect *effect) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_HandCounts[(1 - effect->player) & 1].unk0 == 0) {
            return 0;
        }
        if (Ov020_CountMonstersInHand(1 - effect->player) == 0) {
            return 0x64;
        }
        Ov020_RequestChooseOtherHandCard(effect->player, effect->id, 1);
        return 0x7f;
    case 0x7f: {
        int index = data_ov020_02282a4c.unk6c;
        u32 owner = Ov020_GetCardWord(1 - effect->player, 11, index)->player;

        Ov020_QueueMoveCopyHandToDeck(1 - effect->player, index, 1);
        Ov020_QueueDeckShuffle(owner);
        return 0;
    }
    case 0x64:
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        Ov020_ShowPrompt(effect->player, 0x11);
        return 0x63;
    case 0x63:
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
