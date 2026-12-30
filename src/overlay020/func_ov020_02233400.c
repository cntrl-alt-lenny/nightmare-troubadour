typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x2c];
    u32 unk9E0;
    u8 pad9E4[0x34];
    int unkA18;
    int unkA1C;
    int unkA20;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_022336c0(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void func_ov020_0222c5d8(int kind);
extern int func_ov020_021dc4f0(int player, int count, int reason);
extern void func_ov020_02220e5c(int event, u32 details);

int func_ov020_02233400(void) {
    int blocked;
    int player = data_ov020_0228204c.unk9B0;
    int skipTurn = (func_ov020_021ca8b8(player, 0xb)->unk14 >> 23) & 1;

    if ((func_ov020_021ca8b8(player, 0xb)->unk14 & 1) || skipTurn) {
        blocked = 1;
    } else {
        blocked = 0;
    }
    switch (data_ov020_0228204c.unk9E0) {
    case 0:
        blocked |= Ov020_SlotHasEffect(player, 0xb, 0x14ff);
        if (blocked | Ov020_SlotHasEffect(player, 0xb, 0x1548)) {
            if (gOv020_PlayerTypes[player] == 1 && func_ov020_022336c0(player)) {
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x22), 0, 0, 0);
            } else if (skipTurn) {
                func_ov020_021b8a00(player, 0x132);
            } else {
                func_ov020_021b8a00(player, 0x133);
            }
            Ov020_QueueSetPlayerFlag(player, 0, 0);
            return 1;
        }
        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0xb), 0, 0, 0);
        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x27), 0xd, 0, 0);
        data_ov020_0228204c.unk9E0++;
        return 0;
    case 1:
        data_ov020_0228204c.unk9E0++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[player] == 1) {
            data_ov020_0228204c.unk9E0 += 2;
        } else {
            func_ov020_0222c5d8(1);
            data_ov020_0228204c.unk9E0++;
        }
        return 0;
    case 3:
        if (data_ov020_0228204c.unkA18) {
            if (data_ov020_0228204c.unkA20 == 0xc) {
                data_ov020_0228204c.unk9E0++;
                return 0;
            }
            data_ov020_0228204c.unkA1C = 1;
            data_ov020_0228204c.unk9E0--;
            return 0;
        }
        data_ov020_0228204c.unk9E0--;
        return 0;
    case 4:
        func_ov020_021dc4f0(player, 1, 0);
        data_ov020_0228204c.unk9E0++;
        return 0;
    case 5:
        func_ov020_02220e5c(1, 0);
        data_ov020_0228204c.unk9E0++;
        return 0;
    }
    return 1;
}
