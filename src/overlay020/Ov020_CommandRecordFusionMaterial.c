typedef unsigned char u8;
typedef unsigned short u16;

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
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_02282a4c data_ov020_02282a4c;
extern u16 data_ov020_02282ab8[];
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);

void Ov020_CommandRecordFusionMaterial(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.a;
    int index = gOv020_CommandQueue.b;

    if (gOv020_CommandQueue.step == 0) {
        int cardId;

        Ov020_StartScreenCommand(0x2d, player, slot, index);
        cardId = Ov020_GetRawCardIdAt(player, slot, index);
        data_ov020_02282a4c.unk6C++;
        data_ov020_02282ab8[data_ov020_02282a4c.unk6C] = cardId;
        gOv020_CommandQueue.step++;
    }
    if (Ov020_IsScreenCommandBusy(0x2d) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
