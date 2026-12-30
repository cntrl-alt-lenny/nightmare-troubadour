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
    u32 unk0_0 : 20;
    u32 unk0_20 : 1;
    u32 unk0_21 : 11;
} UnkCardWord;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x4];
    u32 unk1C;
    u8 pad20[0x414 - 0x20];
    UnkCardWord unk414[95];
    UnkCardWord unk590[143];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 unkF98;
} UnkDuel;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
} Unk_021ca8b8;

extern UnkCommandQueue gOv020_CommandQueue;
extern UnkDuel data_ov020_0228104c;

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021bd400(void);

void func_ov020_021d0008(void) {
    int player;
    int i;

    Ov020_StartScreenCommand(0x45, (gOv020_CommandQueue.command & 0x8000) ? 1 : 0, 0, 0);
    for (player = 0; player < 2; player++) {
        for (i = 0; i <= 11; i++) {
            func_ov020_021ca8b8(player, i)->unk14 &= 0xffff;
        }
    }
    data_ov020_0228104c.unkF98 &= 0xffff;
    for (player = 0; player < 2; player++) {
        for (i = 0; i < data_ov020_0228104c.players[player & 1].unk14; i++) {
            data_ov020_0228104c.players[player & 1].unk414[i].unk0_20 = 1;
        }
        for (i = 0; i < data_ov020_0228104c.players[player & 1].unk1C; i++) {
            data_ov020_0228104c.players[player & 1].unk590[i].unk0_20 = 1;
        }
    }
    func_ov020_021bd400();
    gOv020_CommandQueue.active = 0;
}
