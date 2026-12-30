typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[1];
    u8 pad15C[0x670];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa34];
    int unkA34;
    u8 padA38[0x20];
    int unkA58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_0223a8d8(int player, int slot, int index);
extern int func_ov020_0223a7f0(int player, int slot, int index);
extern int func_ov020_0223a864(int player, int slot, int index);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_022448b4(int player, int (*accepts)(int player, int slot, int index));
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021d45b4(int player, int area, int value);

int func_ov020_0223a558(int player, int effectId, int reveal) {
    int (*filter)(int player, int slot, int index) = func_ov020_0223a8d8;
    int opponent;
    Ov020CardWord *card;

    switch (effectId) {
    case 0x1546:
        filter = func_ov020_0223a7f0;
        break;
    case 0x1509:
        filter = func_ov020_0223a864;
        break;
    }

    switch (data_ov020_0228204c.unkA58) {
    case 0:
        func_ov020_021b8a00(player, 0xf4);
        data_ov020_0228204c.unkA58++;
        return 0;
    case 1:
        if (reveal) {
            Ov020_QueueSetHandOpen(1 - player, 1);
        }
        data_ov020_0228204c.unkA58++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[player] == 1) {
            opponent = 1 - player;
            Ov020_QueueCommand((opponent ? 0x8000 : 0) | 0x51, 0, 0, 0);
            if (reveal) {
                data_ov020_02282a4c.unk6C = func_ov020_022448b4(player, filter);
            } else {
                data_ov020_02282a4c.unk6C = Ov020_Random(data_ov020_02281058[opponent & 1].unk0);
            }
            data_ov020_0228204c.unkA58 = 4;
            return 0;
        }
        func_ov020_0222c5a4(filter);
        data_ov020_0228204c.unkA58++;
        return 0;
    case 3:
        if (!func_ov020_0222c4dc()) {
            data_ov020_0228204c.unkA58 = 0;
            return 0;
        }
        data_ov020_02282a4c.unk6C = data_ov020_0228204c.unkA34;
        data_ov020_0228204c.unkA58++;
        return 0;
    case 4:
        opponent = 1 - player;
        card = &data_ov020_0228104c[opponent & 1].hand[data_ov020_02282a4c.unk6C];
        func_ov020_021d45b4(opponent, 0xb, card->copyLow + card->copyHigh * 2);
        data_ov020_0228204c.unkA58++;
        return 0;
    case 5:
        if (reveal) {
            Ov020_QueueSetHandOpen(1 - player, 0);
        }
        data_ov020_0228204c.unkA58++;
        return 0;
    }
    return 1;
}
