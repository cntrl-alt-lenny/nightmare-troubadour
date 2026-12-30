typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0_0 : 1;
    u16 unk0_1 : 5;
    u16 unk0_6 : 8;
    u16 unk0_14 : 1;
    u16 unk0_15 : 1;
} Unk_Pos;

typedef struct {
    u16 unk0;
    Unk_Pos unk2;
    Unk_Pos unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
    int unk814;
    u32 unk818_0 : 13;
    u32 unk818_13 : 19;
} Unk_02280830;

extern Unk_02280830 gOv020_CommandQueue;
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandWaitForTurnDisplay(void) {
    if (Ov020_IsScreenCommandBusy(5) == 0) {
        gOv020_CommandQueue.unk80c = 0;
    }
}
