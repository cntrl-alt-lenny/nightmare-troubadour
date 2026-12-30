typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x9e0 - 0x9b4];
    int unk9E0;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x10];
    int unk10;
    u8 pad14[0x2c];
    int unk40;
    u8 pad44[0x60 - 0x44];
} Ov020AiState;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020AiState data_ov020_0227f858;
extern int gOv020_PlayerTypes[];
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_ClearDuelBytes(void *dst, int size);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int func_ov020_02235a54(void) {
    int side = data_ov020_0228204c.unk9B0;

    switch (data_ov020_0228204c.unk9E0) {
    case 0:
        Ov020_QueueCommand((side != 0 ? 0x8000 : 0) | 2, 0, 0, 0);
        if (gOv020_PlayerTypes[side] == 1) {
            Ov020_ClearDuelBytes(&data_ov020_0227f858, sizeof(data_ov020_0227f858));
        }
        data_ov020_0228204c.unk9E0++;
        return 0;
    case 1:
        if (Ov020_SlotHasEffect(side, 0xb, 0x1356) != 0) {
            Ov020_QueueSetPlayerFlag(side, 0x17, 1);
            return 1;
        }
        break;
    }
    return 1;
}
