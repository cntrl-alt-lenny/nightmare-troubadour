typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    UnkCard card;
    int unk4;
    int unk8;
    int unkc;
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
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);
extern void func_ov020_021bd198(int player, int slot);
extern void func_ov020_021bd6a4(int player, int slot, u16 effect, int all);

void func_ov020_021cd510(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.unk2;
    int toggleFace = gOv020_CommandQueue.unk4;
    int noSource = gOv020_CommandQueue.unk6;
    Unk_021ca8b8 *entry = func_ov020_021ca8b8(player, slot);

    if ((u16)entry->card.id == 0) {
        gOv020_CommandQueue.unk80c = 0;
        return;
    }
    switch (gOv020_CommandQueue.unk810) {
    case 0:
        if (noSource != 0 && toggleFace == 0) {
            Ov020_StartScreenCommand(0x43, player, 1 - entry->unk8, 0);
        }
        gOv020_CommandQueue.unk810++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x43) != 0) {
            return;
        }
        if (noSource != 0 && toggleFace != 0) {
            func_ov020_021ca198(player, slot, 1, 1);
        }
        {
            int flag = (noSource == 0 && toggleFace != 0) ? 1 : 0;
            u16 position = (u8)(toggleFace ^ entry->unkc) | ((u8)(1 - entry->unk8) << 8);

            Ov020_StartScreenCommand(0x1b, player, slot, position | ((u16)flag << 16));
        }
        gOv020_CommandQueue.unk810++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x1b) != 0) {
            return;
        }
        entry->unk8 = !entry->unk8;
        entry->unkc ^= toggleFace;
        if (entry->unkc == 0 && toggleFace != 0) {
            func_ov020_021bd198(player, slot);
        }
        if (entry->unk8 != 0 && func_ov020_021ca8b8(player, slot)->card.id == 0x1743) {
            int i;
            int j;

            for (i = 0; i < 2; i++) {
                for (j = 0; j <= 4; j++) {
                    func_ov020_021bd6a4(i, j, (u8)player | ((u8)slot << 8), 1);
                }
            }
        }
        if (toggleFace != 0) {
            func_ov020_021ca198(player, slot, 0x12, entry->unkc);
        }
        gOv020_CommandQueue.unk80c = 0;
        return;
    }
}
