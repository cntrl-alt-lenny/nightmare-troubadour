typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

extern UnkCommandQueue gOv020_CommandQueue;
extern const int data_ov020_02276738[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cf880(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int slot;
    int i;

    if (gOv020_CommandQueue.unk810 == 0) {
        for (i = 0; i < 5; i++) {
            for (slot = 5; slot < 10; slot++) {
                if (data_ov020_02276738[i] == func_ov020_021ca8b8(player, slot)->card.id) {
                    Ov020_StartScreenCommand(0x3b, player, slot, (u16)((i & 0xff) | 0x100));
                    break;
                }
            }
        }
        gOv020_CommandQueue.unk810++;
    } else {
        if (Ov020_IsScreenCommandBusy(0x3b) == 0) {
            gOv020_CommandQueue.unk80c = 0;
        }
    }
}
