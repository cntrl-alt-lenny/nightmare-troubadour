typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
} UnkCommandQueue;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202a7f8(int id);
extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cb450(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slotOrId = gOv020_CommandQueue.a;
    int increment = gOv020_CommandQueue.b;
    int amount = gOv020_CommandQueue.c;

    if (amount > 0) {
        if (gOv020_CommandQueue.step == 0) {
            Ov020_StartScreenCommand(0x24, (u16)((u8)player | 0x1000), amount, slotOrId);
            gOv020_CommandQueue.step++;
            return;
        }
        if (Ov020_IsScreenCommandBusy(0x24) != 0) {
            return;
        }
    } else {
        int cardId = func_ov020_021ca8b8(player, slotOrId)->unk0;

        if (cardId != 0 && func_0202a7f8(cardId) != 0) {
            if (increment != 0) {
                if (gOv020_CommandQueue.step == 0) {
                    func_ov020_021ca8b8(player, slotOrId)->unk10++;
                    Ov020_StartScreenCommand(0x24, (u16)((u8)player | ((u8)slotOrId << 8)),
                            func_ov020_021ca8b8(player, slotOrId)->unk10, cardId);
                    gOv020_CommandQueue.step++;
                    return;
                }
                if (Ov020_IsScreenCommandBusy(0x24) != 0) {
                    return;
                }
            } else {
                func_ov020_021ca8b8(player, slotOrId)->unk10 = 0;
            }
        }
    }
    gOv020_CommandQueue.active = 0;
}
