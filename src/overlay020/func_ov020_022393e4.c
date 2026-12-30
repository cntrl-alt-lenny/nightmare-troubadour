typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xa04];
    int unka04;
    u8 pada08[0xa50 - 0xa08];
    int unka50;
    int unka54;
    int unka58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x5c];
    u16 unk5C;
    u8 pad5E[0x6c - 0x5e];
    u16 unk6C;
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
/* Empty list: the definition takes three parameters, but this caller also passes a kind in r3. */
extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int func_ov020_022393e4(void) {
    int player = data_ov020_0228204c.unka50;
    int slotOrId = data_ov020_02282a4c.unk5C;

    switch (data_ov020_0228204c.unka58) {
    case 0:
        data_ov020_02282a4c.unk6C = Ov020_Random(6) + 1;
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x5b, slotOrId, data_ov020_02282a4c.unk6C, 0);
        data_ov020_0228204c.unka58++;
        return 0;
    case 1:
        if (func_ov020_021bc208(player, 11, 0x16a5, 1) != 0 &&
                func_ov020_021bc208(player, 11, 0x16a5, 2) == 0) {
            Ov020_AskYesNo(0x120);
            data_ov020_0228204c.unka58++;
            return 0;
        }
        return 1;
    case 2:
        if (data_ov020_0228204c.unka04 == 0) {
            return 1;
        }
        Ov020_QueueShowCardEffect(player, 0x16a5);
        Ov020_QueueAddPlayerEffect(player, 0x16a5, 2, 0);
        data_ov020_0228204c.unka58 = 0;
        return 0;
    }
    return 0;
}
