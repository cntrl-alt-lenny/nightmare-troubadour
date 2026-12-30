typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9a8];
    u32 unk9A8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d4470(int player, u32 mask) {
    int i;
    int count = 0;
    u32 seed = data_ov020_0228204c.unk9A8;

    for (i = 0; i < 5; i++) {
        if (func_ov020_021ca8b8(player, i)->id != 0 && func_ov020_021ca8b8(player, i)->unkC == 0 &&
                func_ov020_021ca8b8(player, i)->unk8 != 0) {
            count++;
        } else {
            mask &= ~(1 << i);
        }
    }
    if (count > 1) {
        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x47), (u16)seed, (u16)(seed >> 16), (u16)mask);
    }
}
