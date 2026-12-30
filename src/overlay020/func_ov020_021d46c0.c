typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef union {
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 unk0_9 : 1;
        u32 unk0_10 : 22;
    } bits;
    u32 raw;
} UnkEvent;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x298 - 0x14];
    Unk_Card unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

extern UnkCount data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281058[];
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021daea0(int player, int copy);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_02220e5c(int event, u32 details);

int func_ov020_021d46c0(int player, Unk_Card *card) {
    UnkEvent event;
    int copy = card->player + (card->index << 1);
    u32 count = data_ov020_0228105c[player & 1].unk0;
    u32 i;

    for (i = 0; i < count; i++) {
        if (copy == data_ov020_0228104c[player & 1].unk298[i].player +
                (data_ov020_0228104c[player & 1].unk298[i].index << 1)) {
            u32 handCount = data_ov020_02281058[player & 1].unk0;

            event.bits.player = player;
            event.bits.unk0_9 = 1;
            event.bits.copy = copy;
            Ov020_QueueCommand(0x3e, (u16)(((copy & 0xff) << 6) | ((player & 1) | 0x1a)),
                    (u16)(((handCount & 0xff) << 6) | ((player & 1) | 0x16)), 0);
            func_ov020_021daea0(player, copy);
            if (card->id == 0x17cc) {
                func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0x34500000 | (card->id & 0xffff),
                        (u16)copy, event.raw);
            }
            func_ov020_02220e5c(0x1a, event.raw);
            return 1;
        }
        count = data_ov020_0228104c[player & 1].unk10;
    }
    return 0;
}
