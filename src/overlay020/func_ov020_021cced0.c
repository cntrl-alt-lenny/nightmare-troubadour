typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202a6c8(int id);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cced0(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.unk2;
    int change = gOv020_CommandQueue.unk4;
    int kind = gOv020_CommandQueue.unk6;
    int cardId = func_ov020_021ca8b8(player, slot)->unk0;

    switch (gOv020_CommandQueue.unk810) {
    case 0:
        if (cardId != 0) {
            int previous = func_ov020_021ca8b8(player, slot)->unk10;

            if (kind != 0) {
                int count = previous - change;

                if (count <= 0) {
                    count = 0;
                }
                func_ov020_021ca8b8(player, slot)->unk10 = count;
            } else {
                int limit = func_0202a6c8(cardId);

                int total = previous + change < limit ? previous + change : limit;

                func_ov020_021ca8b8(player, slot)->unk10 = total;
                if (player == gOv020_DuelInfo.unk4) {
                    Ov020_AddToDuelRecord(0x14, change < limit - previous ? change : limit - previous);
                }
            }
        }
        Ov020_StartScreenCommand(0x25, player, slot,
                (u16)((u8)change | ((u8)kind << 8)) | (func_ov020_021ca8b8(player, slot)->unk10 << 16));
        gOv020_CommandQueue.unk810++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x25) == 0) {
            gOv020_CommandQueue.unk80c = 0;
        }
        return;
    }
}
