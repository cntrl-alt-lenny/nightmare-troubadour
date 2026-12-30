typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x9ec];
    int unk9EC;
    int unk9F0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_02232a6c(int player) {
    if (Ov020_SlotHasEffect(player, 0xb, 0x16a1) != 0) {
        Ov020_QueueRemoveSlotEffect(player, 0xb, 0x16a1, 1);
        func_ov020_021b8a00(player, 0x136);
        data_ov020_0228204c.unk9EC = 0xd;
        data_ov020_0228204c.unk9F0 = 0;
        return 0;
    }
    Ov020_QueueCommand((player ? 0x8000 : 0) | 0x17, 1, 0, 0);
    Ov020_QueueCommand((player ? 0x8000 : 0) | 0xe, 0, 0, 0);
    return 1;
}
