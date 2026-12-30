typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020CardLocation;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
    int unk814;
    u32 unk818 : 13;
    u32 unk818_13 : 19;
} UnkCommandQueue;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void func_ov020_021bd034(int oldSource, u16 newSource);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021cd7b0(void) {
    int firstPlayer = gOv020_CommandQueue.unk2 & 0xff;
    int firstSlot = (gOv020_CommandQueue.unk2 >> 8) & 0xff;
    int secondPlayer = gOv020_CommandQueue.unk4 & 0xff;
    int secondSlot = (gOv020_CommandQueue.unk4 >> 8) & 0xff;
    Unk_021ca8b8 secondCopy;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.unk810) {
    case 0:
        if (!func_ov020_021ca8b8(firstPlayer, firstSlot)->unk0) {
            gOv020_CommandQueue.unk80c = 0;
            return;
        }
        if (!func_ov020_021ca8b8(secondPlayer, secondSlot)->unk0) {
            gOv020_CommandQueue.unk80c = 0;
            return;
        }
        Ov020_CopyDuelBytes(&secondCopy, func_ov020_021ca8b8(secondPlayer, secondSlot), sizeof(Unk_021ca8b8));
        Ov020_CopyDuelBytes(func_ov020_021ca8b8(secondPlayer, secondSlot),
                func_ov020_021ca8b8(firstPlayer, firstSlot), sizeof(Unk_021ca8b8));
        Ov020_CopyDuelBytes(func_ov020_021ca8b8(firstPlayer, firstSlot), &secondCopy, sizeof(Unk_021ca8b8));
        func_ov020_021ca8b8(firstPlayer, firstSlot)->unk14 &= ~0x100000;
        func_ov020_021ca8b8(secondPlayer, secondSlot)->unk14 &= ~0x100000;
        func_ov020_021bd034((u16)((u8)firstPlayer | ((u8)firstSlot << 8)),
                (u16)((u8)(secondPlayer + 2) | ((u8)secondSlot << 8)));
        func_ov020_021bd034((u16)((u8)secondPlayer | ((u8)secondSlot << 8)),
                (u16)((u8)firstPlayer | ((u8)firstSlot << 8)));
        func_ov020_021bd034((u16)((u8)(secondPlayer + 2) | ((u8)secondSlot << 8)),
                (u16)((u8)secondPlayer | ((u8)secondSlot << 8)));
        gOv020_CommandQueue.unk6 = func_ov020_021ca8b8(firstPlayer, firstSlot)->unk0;
        gOv020_CommandQueue.unk818 = func_ov020_021ca8b8(secondPlayer, secondSlot)->unk0;
        func_ov020_021ca8b8(firstPlayer, firstSlot)->unk0 = 0;
        func_ov020_021ca8b8(secondPlayer, secondSlot)->unk0 = 0;
        gOv020_CommandQueue.unk810++;
        return;
    case 1:
        from.player = (u16)firstPlayer;
        from.area = (u16)firstSlot;
        from.index = 0;
        from.battlePosition = (u16)func_ov020_021ca8b8(firstPlayer, firstSlot)->unk8;
        from.faceUp = (u16)func_ov020_021ca8b8(firstPlayer, firstSlot)->unkC;
        to.player = (u16)secondPlayer;
        to.area = (u16)secondSlot;
        to.index = 0;
        to.battlePosition = (u16)func_ov020_021ca8b8(secondPlayer, secondSlot)->unk8;
        to.faceUp = (u16)func_ov020_021ca8b8(secondPlayer, secondSlot)->unkC;
        Ov020_StartScreenCommand(0x1a, 0, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.unk810++;
        return;
    case 2:
        func_ov020_021ca8b8(firstPlayer, firstSlot)->unk0 = gOv020_CommandQueue.unk6;
        func_ov020_021ca8b8(secondPlayer, secondSlot)->unk0 = gOv020_CommandQueue.unk818;
        break;
    }
    gOv020_CommandQueue.unk80c = 0;
}
