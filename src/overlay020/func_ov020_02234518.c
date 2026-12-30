typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u32 unk4;
} Unk_0227c648;

typedef struct {
    int unk0;
    int unk4;
} Unk_0227c64c;

typedef struct {
    char pad0[0x9e8];
    u32 unk9e8;
    char pad9ec[0x18];
    int unka04;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_0227c648 data_ov020_0227c648[];
extern Unk_0227c64c data_ov020_0227c64c[];
extern int gOv020_PlayerTypes[];

extern int func_ov020_021eef38(u32 packed, u16 copy, int value);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(char *text);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int func_ov020_02234518(int player) {
    char text[0x100];
    u32 id;
    u32 packed;
    u32 i = data_ov020_0228204c.unk9e8;

    if (i < 5) {
        if (i < 5) {
            packed = (((u32)player << 31) & 0x80000000) | 0xa500000;
            do {
                id = data_ov020_0227c648[i].unk0;
                if (func_ov020_021eef38(packed | (id & 0xffff), 0, 0) != 0) {
                    if (gOv020_PlayerTypes[player] != 1 && data_ov020_0227c64c[i].unk0 != 0) {
                        Ov020_FormatText(text, 0xfa, Card_GetName(id));
                        Ov020_AskYesNo(text);
                    } else {
                        data_ov020_0228204c.unka04 = 1;
                    }
                    data_ov020_0228204c.unk9e8 += 5;
                    return 0;
                }
                i = data_ov020_0228204c.unk9e8 + 1;
                data_ov020_0228204c.unk9e8 = i;
            } while (i < 5);
        }
    } else {
        u32 index = i - 5;
        if (data_ov020_0228204c.unka04 != 0) {
            func_ov020_021e04ec((((u32)player << 31) & 0x80000000) | 0xa500000 |
                                    (data_ov020_0227c648[index].unk0 & 0xffff),
                                0, 0);
        } else {
            Ov020_QueueRemoveSlotEffect(player, 0xb, data_ov020_0227c648[index].unk0, 0);
            data_ov020_0228204c.unk9e8++;
        }
        data_ov020_0228204c.unk9e8 -= 5;
        return data_ov020_0228204c.unk9e8 >= 5;
    }
    return 1;
}
