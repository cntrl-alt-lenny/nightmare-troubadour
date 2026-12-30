typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_Player data_ov020_02281060[];
extern Unk_Player data_ov020_02281068[];
extern int func_ov020_021bdd4c(int player, int idx);
extern void func_ov020_021c5918(int player, u16 idx);
extern int func_ov020_021bdbe4(int copy);
extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int func_ov020_021bdcc0(int player, int idx);
extern void func_ov020_021c57fc(int player, u16 idx);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int func_ov020_021bdc34(int player, int copy);

void func_ov020_021cccac(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.unk2;
    int copy = gOv020_CommandQueue.unk4;
    int flag = gOv020_CommandQueue.unk6 & 1;
    int handIndex;

    switch (gOv020_CommandQueue.unk810) {
    case 0:
        if (area == 0xe) {
            if (func_ov020_021bdd4c(player, copy) != data_ov020_02281060[player & 1].unk0 - 1) {
                func_ov020_021c5918(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, func_ov020_021bdbe4(copy));
            }
        }
        if (area == 0xf) {
            if (func_ov020_021bdcc0(player, copy) != data_ov020_02281068[player & 1].unk0 - 1) {
                func_ov020_021c57fc(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, func_ov020_021bdbe4(copy));
            }
        }
        gOv020_CommandQueue.unk810++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        if (area != 0xb) {
            handIndex = 0;
        } else {
            handIndex = func_ov020_021bdc34(player, copy);
        }
        Ov020_StartScreenCommand(0x17, (u16)((u8)player | ((u8)flag << 8)), area, handIndex);
        gOv020_CommandQueue.unk810++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x17) == 0) {
            gOv020_CommandQueue.unk80c = 0;
        }
        return;
    }
}
