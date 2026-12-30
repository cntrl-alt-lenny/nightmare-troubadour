typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 6;
    u32 unk0_7 : 2;
    u32 unk0_9 : 15;
    u32 unk0_24 : 8;
    u32 pad4;
    u8 unk8;
    u8 pad9[0x14 - 0x9];
    u8 unk14;
} Ov020Summon;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
} Unk_0228204c;

extern Ov020Summon data_ov020_0227f840;
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];

extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c346c(int player, int cardId, int exceptPosition);
extern int func_ov020_021ef2ec(Ov020Effect *effect, Ov020Effect *other);
extern int Ov020_AskYesNo(int text);
extern int func_ov020_0223f928(void);

int func_ov020_0223e124(void) {
    switch (data_ov020_0227f840.unk14) {
    case 0:
    case 30:
        data_ov020_0228204c.unkA04 = 0;
        if ((data_ov020_0227f840.unk0_7 == 0 || Ov020_CountActiveCards(0x135d) != 0) &&
                func_ov020_021c346c(data_ov020_0227f840.unk0_0, data_ov020_0227f840.unk0_9, -1) >= 3) {
            Ov020Effect effect = {0};

            effect.id = data_ov020_0227f840.unk0_9;
            effect.player = data_ov020_0227f840.unk0_0;
            effect.slot = 0;
            effect.copy = data_ov020_0227f840.unk0_24;
            effect.category = 1;
            if (func_ov020_021ef2ec(&effect, 0) != 0) {
                if (gOv020_PlayerTypes[data_ov020_0227f840.unk0_0] == 1) {
                    data_ov020_0228204c.unkA04 = 1;
                } else {
                    Ov020_AskYesNo(0x123);
                }
            }
        }
        data_ov020_0227f840.unk8 = 0;
        data_ov020_0227f840.unk14 = 1;
        return 0;
    case 1:
        if (data_ov020_0228204c.unkA04 != 0) {
            data_ov020_0227f840.unk14 = 31;
        } else {
            data_ov020_0227f840.unk14 = 0;
        }
        break;
    }
    return func_ov020_0223f928();
}
