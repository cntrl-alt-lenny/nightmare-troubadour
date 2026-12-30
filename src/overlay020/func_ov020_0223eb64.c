typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 pad9[0xb];
    u8 unk14;
} Ov020Summon;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
} Unk_0228204c;

extern Ov020Summon data_ov020_0227f840;
extern UnkCount data_ov020_02281058[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c346c(int player, int cardId, int exceptPosition);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern int func_ov020_0223f928(void);

int func_ov020_0223eb64(void) {
    char text[0x100];

    switch (data_ov020_0227f840.unk14) {
    case 0:
        if (data_ov020_0227f840.position == 0
            && data_ov020_02281058[data_ov020_0227f840.player & 1].unk0 == 1
            && Ov020_CountFreeMonsterZones(data_ov020_0227f840.player) != 0) {
            if (func_ov020_021c346c(data_ov020_0227f840.player, data_ov020_0227f840.card, -1) > 1) {
                if (gOv020_PlayerTypes[data_ov020_0227f840.player] == 1) {
                    data_ov020_0228204c.unkA04 = 1;
                } else {
                    Ov020_FormatText(text, 0x72, Card_GetName(data_ov020_0227f840.card));
                    Ov020_AskYesNo((int)text);
                }
            } else {
                data_ov020_0228204c.unkA04 = 1;
            }
        } else {
            data_ov020_0228204c.unkA04 = 0;
        }
        data_ov020_0227f840.unk14++;
        return 0;
    case 1:
        if (data_ov020_0228204c.unkA04 != 0) {
            data_ov020_0227f840.unk8 = 0;
            return 1;
        }
        data_ov020_0227f840.unk14 = 0;
        break;
    }
    return func_ov020_0223f928();
}
