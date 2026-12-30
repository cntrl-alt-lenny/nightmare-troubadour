typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x10];
    int unk9C4;
    u8 pad9C8[0x18];
    int unk9E0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_02238738(void) {
    int player = data_ov020_0228204c.unk9B0;
    switch (data_ov020_0228204c.unk9E0) {
    case 0:
        Ov020_QueueCommand((player ? 0x8000 : 0) | 3, 0, 0, 0);
        data_ov020_0228204c.unk9E0++;
        return 0;
    case 1:
        if (data_ov020_0228204c.unk9C4 != 0) {
            Ov020_QueueCommand((player ? 0x8000 : 0) | 0x22, 1, 0, 0);
        } else {
            Ov020_QueueCommand((player ? 0x8000 : 0) | 4, 0, 0, 0);
        }
        data_ov020_0228204c.unk9E0++;
        return 0;
    }
    return 0;
}
