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
    u32 unk0_13 : 8;
    u32 unk0_21 : 1;
    u32 unk0_22 : 10;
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
    int player;
    int other;
} Ov020Battle;

typedef struct {
    int unk0;
    u8 pad4[0x24];
} Unk_0227f96c;

typedef struct {
    u8 pad0[0xf9c];
    u32 unkF9C;
} Unk_0228104c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_021ca8b8 data_ov020_0227f9c0[];
extern Ov020Battle gOv020_Battle;
extern Unk_0227f96c data_ov020_0227f96c[];
extern Unk_0228104c data_ov020_0228104c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void func_ov020_021bd830(int player, int slot);
extern void Ov020_CopyDuelBytes(void *destination, const void *source, int size);
extern void func_ov020_021bbe28(void *dst, int size);

void func_ov020_021ca8e0(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.a;
    int index = gOv020_CommandQueue.b;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        from.player = (u16)player;
        from.area = 0;
        from.index = (u16)slot;
        from.unk0_15 = func_ov020_021ca8b8(player, slot)->unk8;
        from.unk0_14 = func_ov020_021ca8b8(player, slot)->unkC;
        to.player = (u16)player;
        to.area = (u16)slot;
        to.index = 0xff;
        to.unk0_15 = from.unk0_15;
        to.unk0_14 = from.unk0_14;
        Ov020_StartScreenCommand(0x19, func_ov020_021ca8b8(player, slot)->unk0, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        func_ov020_021bd830(player, slot);
        Ov020_CopyDuelBytes(&data_ov020_0227f9c0[index], func_ov020_021ca8b8(player, slot), sizeof(Unk_021ca8b8));
        data_ov020_0227f9c0[index].unk0_21 = data_ov020_0227f96c[gOv020_Battle.player ^ index].unk0;
        func_ov020_021bbe28(func_ov020_021ca8b8(player, slot), sizeof(Unk_021ca8b8));
        data_ov020_0228104c.unkF9C &= ~(1 << (slot + (player << 4)));
        gOv020_CommandQueue.active = 0;
        return;
    }
}
