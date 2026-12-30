typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0;
    u16 unk2 : 4;
    u16 unk2_4 : 4;
    u16 unk2_8 : 8;
    u16 unk4;
    u16 unk6;
} Ov020Node;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x7cc - 0x10];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020Node data_ov020_022821f4[];
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueShowCardEffect(int player, int cardId);

int func_ov020_02237850(int player) {
    if (Ov020_SlotHasEffect(player, 0xb, 0x12c8) != 0) {
        int current = func_ov020_021ca8b8(player, 0xb)->unk12;

        while (current != 0) {
            Ov020Node *node = &data_ov020_022821f4[current];

            current = node->unk6;
            if (node->unk2 == 1 && node->unk0 == 0x12c8) {
                int remaining = 4 - ((u32)node->unk2_4 >> 1);

                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x3a), 0x12c8, 1,
                        (u16)remaining);
                if (node->unk2_4 == 0) {
                    int copy = node->unk4;
                    u32 found = Ov020_FindCard(copy);

                    if ((((u16)found >> 8) & 0xff) == 0xf) {
                        int owner = (u8)found;

                        Ov020_QueueShowCardEffect(player, 0x12c8);
                        Ov020_QueueCommand(0x3e,
                                (u16)(((owner & 1) | 0x1e) | ((copy & 0xff) << 6)),
                                (u16)(((data_ov020_0228104c[player & 1].unkC & 0xff) << 6)
                                        | ((player & 1) | 0x16)),
                                0);
                    }
                }
            }
        }
    }
    return 1;
}
