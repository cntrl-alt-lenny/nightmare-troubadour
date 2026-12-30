typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    int unk4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

typedef struct {
    int serial[3][2];
} Unk_0227e694;

extern const Unk_0227e694 data_ov020_0227e694;
extern const int data_ov020_0227677c[3];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);
extern int func_ov020_021c6c60(int player, int slot);
extern int func_ov020_021c0420(int player, int slot, int opposing);
extern void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
extern void func_ov020_021da980(void);
extern void func_ov020_021d5df0(int player, int slot, int c, int d, int cardId);
extern void Ov020_EndEventGroup(void);

int func_ov020_0222ab60(void) {
    Unk_0227e694 latest = data_ov020_0227e694;
    int positionEffect[2][5];
    int changed = 0;
    int side, applies, latestSerial, changes, rule, player, slot;
    int activeCount = 0;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
                    (func_ov020_021ca8b8(player, slot)->unkC &
                     ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                for (rule = 0; rule < 3; rule++) {
                    if (data_ov020_0227677c[rule] == func_ov020_021ca8b8(player, slot)->unk0) {
                        int serial = func_ov020_021ca8b8(player, slot)->unk4;
                        activeCount++;
                        latest.serial[rule][player] = latest.serial[rule][player] > serial
                                                              ? latest.serial[rule][player]
                                                              : serial;
                    }
                }
            }
        }
    }
    if (activeCount == 0) {
        return 0;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_021ca8b8(player, slot)->unk0 != 0 &&
                    func_ov020_021ca8b8(player, slot)->unkC != 0) {
                latestSerial = latest.serial[0][0] > latest.serial[0][1] ? latest.serial[0][0]
                                                                         : latest.serial[0][1];
                positionEffect[player][slot] = 0;
                if (latestSerial >= 0) {
                    positionEffect[player][slot] = 0x15fb;
                }
                if (latest.serial[1][0] > latestSerial || latest.serial[1][1] > latestSerial) {
                    if (func_ov020_021c6c50(player, slot) == 1) {
                        positionEffect[player][slot] = 0x10ef;
                    }
                }
                if (func_ov020_021c6c60(player, slot) >= 4) {
                    if (latest.serial[2][player] > latestSerial &&
                            func_ov020_021c0420(player, slot, 0) == 0) {
                        positionEffect[player][slot] = 0x17a6;
                    }
                    if (latest.serial[2][1 - player] > latestSerial &&
                            func_ov020_021c0420(player, slot, 1) == 0) {
                        positionEffect[player][slot] = 0x17a6;
                    }
                }
            }
        }
    }
    for (rule = 0; rule < 3; rule++) {
        if (latest.serial[rule][0] >= 0 || latest.serial[rule][1] >= 0) {
            changes = 0;
            for (side = 0; side < 2; side++) {
                player = data_ov020_0228204c.unk9b0 ^ side;
                for (slot = 0; slot <= 4; slot++) {
                    if (func_ov020_021ca8b8(player, slot)->unk0 != 0 &&
                            func_ov020_021ca8b8(player, slot)->unkC != 0) {
                        if (data_ov020_0227677c[rule] == positionEffect[player][slot]) {
                            applies = 0;
                            switch (data_ov020_0227677c[rule]) {
                            case 0x10ef:
                            case 0x17a6:
                                applies = func_ov020_021ca8b8(player, slot)->unk8 == 0;
                                break;
                            case 0x15fb:
                                applies = func_ov020_021ca8b8(player, slot)->unk8;
                                break;
                            }
                            if (applies) {
                                if (changes++ == 0) {
                                    Ov020_QueueShowActiveCardEffects(-1, data_ov020_0227677c[rule]);
                                }
                                func_ov020_021da980();
                                func_ov020_021d5df0(player, slot, 0, 0, data_ov020_0227677c[rule]);
                                Ov020_EndEventGroup();
                                changed = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return changed;
}
