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
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 unk0_14 : 1;
    u16 unk0_15 : 1;
} Ov020CardLocation;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
    u8 pad814[4];
    Ov020CardWord unk818;
} UnkCommandQueue;

typedef struct {
    u8 pad0[0xf9c];
    u32 unkF9C;
} Unk_0228104c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020CardWord data_ov020_02281048;
extern Unk_0228104c data_ov020_0228104c;

extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_021be670(void *dst, Ov020CardWord *card);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void func_ov020_021bbe28(void *dst, int size);
extern void func_ov020_021bd034(int oldSource, u16 newSource);
extern void func_ov020_021bd728(Unk_021ca8b8 *slot);

void func_ov020_021cdbf4(void) {
    int src = gOv020_CommandQueue.unk2;
    int sourcePlayer = (u8)src;
    int sourceSlot = (u8)(src >> 8);
    int dst = gOv020_CommandQueue.unk4;
    int targetPlayer = (u8)dst;
    int targetSlot = (u8)(dst >> 8);
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.unk810) {
    case 0:
        if (sourceSlot > 10 || targetSlot > 10) {
            gOv020_CommandQueue.unk80c = 0;
            return;
        }
        gOv020_CommandQueue.unk810++;
        return;
    case 1:
        func_ov020_021be670(&data_ov020_02281048, Ov020_GetCardWord(sourcePlayer, sourceSlot, 0));
        from.player = (u16)sourcePlayer;
        from.area = (u16)sourceSlot;
        from.index = 0;
        from.unk0_15 = (u16)func_ov020_021ca8b8(sourcePlayer, sourceSlot)->unk8;
        from.unk0_14 = (u16)func_ov020_021ca8b8(sourcePlayer, sourceSlot)->unkC;
        to.player = (u16)targetPlayer;
        to.area = (u16)targetSlot;
        to.index = 0;
        to.unk0_15 = from.unk0_15;
        to.unk0_14 = from.unk0_14;
        if (targetSlot >= 5) {
            to.unk0_15 = 0;
        }
        Ov020_StartScreenCommand(0x18, gOv020_CommandQueue.unk818.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.unk810++;
        return;
    default:
        Ov020_CopyDuelBytes(func_ov020_021ca8b8(targetPlayer, targetSlot),
                func_ov020_021ca8b8(sourcePlayer, sourceSlot), sizeof(Unk_021ca8b8));
        func_ov020_021be670(func_ov020_021ca8b8(targetPlayer, targetSlot), &data_ov020_02281048);
        func_ov020_021bbe28(func_ov020_021ca8b8(sourcePlayer, sourceSlot), sizeof(Unk_021ca8b8));
        data_ov020_0228104c.unkF9C &= ~(1 << (sourceSlot + (sourcePlayer << 4)));
        func_ov020_021ca8b8(targetPlayer, targetSlot)->unk14 &= ~0x100000;
        func_ov020_021bd034((u16)((u8)sourcePlayer | ((u8)sourceSlot << 8)),
                (u16)((u8)targetPlayer | ((u8)targetSlot << 8)));
        if (targetSlot >= 5) {
            func_ov020_021bd728(func_ov020_021ca8b8(targetPlayer, targetSlot));
            func_ov020_021ca8b8(targetPlayer, targetSlot)->unk8 = 0;
        }
        gOv020_CommandQueue.unk80c = 0;
        return;
    }
}
