typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} CardWord;

typedef struct {
    int count;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x158];
    CardWord hand[1];
    u8 pad15c[0x670];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa58];
    int unkA58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021d45b4(int player, int area, int value);
extern void func_ov020_021d5394(int player, int handIndex, int opposing);

int func_ov020_0223aa80(int player, int opposing, int count) {
    int index;

    if (data_ov020_02281058[player & 1].count == 0) {
        return 1;
    }
    if (data_ov020_0228204c.unkA58 == 0) {
        data_ov020_02282a4c.unk6e = count;
        data_ov020_0228204c.unkA58++;
        return 0;
    }
    if (data_ov020_02282a4c.unk6e != 0) {
        index = Ov020_Random(data_ov020_02281058[player & 1].count);
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x51, 0, 0, 0);
        func_ov020_021d45b4(player, 0xb,
                data_ov020_0228104c[player & 1].hand[index].unk0_13 +
                        data_ov020_0228104c[player & 1].hand[index].unk0_22 * 2);
        func_ov020_021d5394(player, index, opposing);
        data_ov020_02282a4c.unk6e--;
        return 0;
    }
    return 1;
}
