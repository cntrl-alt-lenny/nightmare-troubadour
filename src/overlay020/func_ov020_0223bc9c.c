typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xa2c];
    int unka2c;
    int unka30;
    int unka34;
    u8 pada38[0x20];
    int unka58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x5e];
    u16 unk5e;
    u8 pad60[0xc];
    u16 unk6c;
} Unk_02282a4c;

typedef struct {
    int unk0;
    u8 pad4[0x18];
    int unk1c;
} Ov020Battle;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern Ov020Battle gOv020_Battle;
extern int gOv020_PlayerTypes[];

extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int func_ov020_0222c4dc(void);
extern int func_ov020_0223c18c(int player, int area, int index);
extern int func_ov020_0223bf5c(int player, int area, int index);
extern int func_ov020_0223c0c0(int player, int area, int index);
extern int func_ov020_0223c05c(int player, int area, int index);
extern int func_ov020_0223bfc8(int player, int area, int index);

int func_ov020_0223bc9c(int player, int id) {
    switch (data_ov020_0228204c.unka58) {
    case 0:
        switch (id) {
        case 0x12dc:
            func_ov020_021b8a00(player, 0x12);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224dcf4(player, id, func_ov020_0223c18c);
            } else {
                func_ov020_0222c5a4(func_ov020_0223c18c);
            }
            break;
        case 0x139c:
            gOv020_Battle.unk0 = 1 - player;
            gOv020_Battle.unk1c = data_ov020_02282a4c.unk5e;
            Ov020_StartScreenCommand(0xb, data_ov020_02282a4c.unk5e, player, -1);
            Ov020_StartScreenCommand(0xa, 0, 0, 0);
            func_ov020_021b8a00(player, 0xde);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224dcf4(player, id, func_ov020_0223bf5c);
            } else {
                func_ov020_0222c5a4(func_ov020_0223bf5c);
            }
            break;
        case 0x142a:
            func_ov020_021b8a00(player, 0x95);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224dcf4(player, id, func_ov020_0223c0c0);
            } else {
                func_ov020_0222c5a4(func_ov020_0223c0c0);
            }
            break;
        case 0x1544:
        case 0x15f3:
            func_ov020_021b8a00(player, 0x7b);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224dcf4(player, id, func_ov020_0223c05c);
            } else {
                func_ov020_0222c5a4(func_ov020_0223c05c);
            }
            break;
        case 0x16df:
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224dcf4(player, id, func_ov020_0223bfc8);
            } else {
                func_ov020_0222c5a4(func_ov020_0223bfc8);
            }
            break;
        }
        data_ov020_0228204c.unka58++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc() != 0) {
            data_ov020_02282a4c.unk6c = (u8)data_ov020_0228204c.unka2c
                | ((u8)(data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34) << 8);
            data_ov020_0228204c.unka58++;
            return 0;
        }
        data_ov020_0228204c.unka58--;
        return 0;
    default:
        return 1;
    }
}
