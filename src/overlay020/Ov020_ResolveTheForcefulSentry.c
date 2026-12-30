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
    u16 choiceOK : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 trapsProtected : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[2];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

extern UnkState gOv020_Chain;
extern Unk_02282a4c data_ov020_02282a4c;

extern void Ov020_RequestChooseHandCard(int player, int effectId);
extern void Ov020_RequestChooseOtherHandCard(int player, int effectId, int value);
extern Unk_Card *Ov020_GetCardWord(int player, int loc, int idx);
extern void Ov020_QueueMoveCopyHandToDeck(int player, int index, int onTop);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveTheForcefulSentry(Ov020Effect *effect) {
    int handPlayer = effect->targets[0] & 1;
    int index;
    int owner;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.unk4a0) {
    case 0x80:
        if (handPlayer == effect->player) {
            Ov020_RequestChooseHandCard(effect->player, effect->id);
        } else {
            Ov020_RequestChooseOtherHandCard(effect->player, effect->id, 1);
        }
        return 0x7f;
    case 0x7f:
        index = data_ov020_02282a4c.unk6C;
        owner = Ov020_GetCardWord(handPlayer, 0xb, index)->player;
        Ov020_QueueMoveCopyHandToDeck(handPlayer, index, 1);
        Ov020_QueueDeckShuffle(owner);
        return 0x64;
    default:
        return 0;
    }
}
