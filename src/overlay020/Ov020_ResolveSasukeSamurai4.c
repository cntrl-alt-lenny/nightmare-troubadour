typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

typedef struct {
    int player;
    int other;
    u8 pad8[0x14];
    int slot;
    int otherSlot;
} Ov020Battle;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern Ov020Battle gOv020_Battle;

extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_AskForCoinChoice(int text);
extern void func_ov020_02238c34(int player, int slot, int count, int prediction);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveSasukeSamurai4(Ov020Effect *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = Ov020_Random(2);
        } else {
            Ov020_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        func_ov020_02238c34(effect->player, effect->slot, 1, data_ov020_0228204c.dialogResult == 0);
        return 0x7e;
    case 0x7e:
        if (data_ov020_02282a4c.replyValues[1] != 0) {
            if (gOv020_Battle.player == effect->player && gOv020_Battle.slot == effect->slot) {
                Ov020_DestroySlot(effect, gOv020_Battle.other, gOv020_Battle.otherSlot);
            } else {
                Ov020_DestroySlot(effect, gOv020_Battle.player, gOv020_Battle.slot);
            }
        }
        return 0;
    }
    return 0;
}
