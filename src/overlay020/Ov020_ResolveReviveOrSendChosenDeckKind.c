typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
} UnkState;

typedef struct {
    int deckCount;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_Player data_ov020_0228105c[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_ResolveReviveSelf(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void func_ov020_02238ce8(int player, int effectId, int value);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveReviveOrSendChosenDeckKind(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->event == 2) {
        return Ov020_ResolveReviveSelf(effect, previous);
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (data_ov020_0228105c[(1 - effect->player) & 1].deckCount == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 0;
        } else {
            func_ov020_021b88fc(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 0xf);
        }
        return 0x7f;
    case 0x7f:
        data_ov020_02280274.targetIndex = data_ov020_0228204c.dialogResult;
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, data_ov020_0228204c.dialogResult);
        return 0x7e;
    case 0x7e:
        func_ov020_02238ce8(1 - effect->player, effect->id, data_ov020_02280274.targetIndex);
        return 0x7d;
    case 0x7d:
        if (data_ov020_02282a4c.replyValues[0] != 0) {
            func_ov020_021dbd6c(1 - effect->player, data_ov020_02282a4c.replyValues[0], 0, 1);
            return 0x7b;
        }
        func_ov020_021b8a00(effect->player, 0xd);
        return 0x7c;
    case 0x7c:
        func_ov020_02238da8(effect->player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 0;
    }
    return 0;
}
