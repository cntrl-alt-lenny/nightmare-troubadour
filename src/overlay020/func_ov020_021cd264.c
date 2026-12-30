typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
} UnkCommandQueue;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    int unk4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9ac];
    int unk9ac;
} Unk_0228204c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);
extern void func_ov020_021bd198(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cd264(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.a;
    Unk_021ca8b8 *entry = func_ov020_021ca8b8(player, slot);
    int cardId = func_ov020_021ca8b8(player, slot)->unk0;
    int displayedFace = gOv020_CommandQueue.b;
    int flags = gOv020_CommandQueue.c;
    int battle = flags & 1;
    int summon = flags & 2;
    int activation = flags & 4;
    int display = flags & 8;

    if (cardId == 0) {
        gOv020_CommandQueue.active = 0;
        return;
    }
    switch (gOv020_CommandQueue.step) {
    case 0:
        if (battle != 0) {
            Ov020_StartScreenCommand(0x44, player, cardId, 0);
        }
        if (activation != 0) {
            Ov020_StartScreenCommand(0x44, player, cardId, 1);
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x44) != 0) {
            return;
        }
        if (activation != 0 || summon != 0) {
            func_ov020_021ca198(player, slot, 1, 1);
        }
        if (display != 0) {
            Ov020_StartScreenCommand(0x1b, player, slot,
                    (u16)((u8)displayedFace | ((u8)entry->unk8 << 8)) | 0x10000);
        } else {
            Ov020_StartScreenCommand(0x1b, player, slot,
                    ((u16)(summon != 0 ? 0 : 1) << 16) |
                    (u16)((u8)(1 - entry->unkC) | ((u8)entry->unk8 << 8)));
        }
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x1b) != 0) {
            return;
        }
        if (display == 0) {
            entry->unkC = entry->unkC == 0 ? 1 : 0;
            if (entry->unkC != 0) {
                entry->unk4 = data_ov020_0228204c.unk9ac++;
            } else {
                func_ov020_021bd198(player, slot);
            }
            if (slot <= 4) {
                func_ov020_021ca198(player, slot, 0x12, entry->unkC);
            }
        }
        if (activation != 0) {
            Ov020_StartScreenCommand(0x40, player, cardId, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        if (Ov020_IsScreenCommandBusy(0x40) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
