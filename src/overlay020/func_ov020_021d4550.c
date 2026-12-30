typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x298];
    UnkCard unk298[1];
    u8 pad29c[0x530];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d4550(int player) {
    int flag = player ? 0x8000 : 0;
    UnkPlayer *row = &data_ov020_0228104c[player & 1];

    Ov020_QueueCommand((u16)(flag | 0x28), 0xd,
            (u16)(row->unk298[0].unk0_22 * 2 + row->unk298[0].unk0_13), 1);
}
