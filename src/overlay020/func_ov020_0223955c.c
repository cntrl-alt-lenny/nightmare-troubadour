typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
    u8 padA08[0xa50 - 0xa08];
    int unkA50;
    u8 padA54[0xa58 - 0xa54];
    int unkA58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x5c];
    u16 unk5C;
    u16 unk5E;
    u8 pad60[0x6c - 0x60];
    u16 unk6C;
    u16 unk6E;
} Unk_02282a4c;

typedef struct {
    int unk0;
    int localPlayer;
    int unk8;
} Ov020DuelInfo;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern int gOv020_PlayerTypes[];
extern Ov020DuelInfo gOv020_DuelInfo;
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int Ov020_GetDuelRecord(int id);
extern void Ov020_UpdateDuelRecordMax(int id, int value);
extern void Ov020_SetDuelRecord(int id, int value);

int func_ov020_0223955c(void) {
    int packed = data_ov020_02282a4c.unk5E;
    int player = data_ov020_0228204c.unkA50;
    int count = packed & 0xff;
    int prediction = (packed >> 8) & 0xff;
    int slot = data_ov020_02282a4c.unk5C;
    int i;

    switch (data_ov020_0228204c.unkA58) {
    case 0:
        data_ov020_02282a4c.unk6C = 0;
        data_ov020_02282a4c.unk6E = 0;
        for (i = 0; i < count; i++) {
            int toss = Ov020_Random(2);
            data_ov020_02282a4c.unk6C = toss + (data_ov020_02282a4c.unk6C << 1);
            data_ov020_02282a4c.unk6E += toss == prediction ? 1 : 0;
        }
        Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x5a, slot, (u8)count | ((u8)prediction << 8),
                           data_ov020_02282a4c.unk6C);
        data_ov020_0228204c.unkA58++;
        return 0;
    case 1:
        if (func_ov020_021c45c8(player, 0x150f) != 0 && Ov020_SlotHasEffect(player, 0xb, 0x150f) == 0) {
            if (gOv020_PlayerTypes[player] == 1) {
                data_ov020_0228204c.unkA04 = data_ov020_02282a4c.unk6E <= count / 2 ? 1 : 0;
            } else {
                Ov020_AskYesNo(0x11f);
            }
            data_ov020_0228204c.unkA58++;
            return 0;
        }
        break;
    case 2:
        if (data_ov020_0228204c.unkA04 != 0) {
            Ov020_QueueShowActiveCardEffects(player, 0x150f);
            Ov020_QueueAddPlayerEffect(player, 0x150f, 1, 0);
            data_ov020_0228204c.unkA58 = 0;
            return 0;
        }
        break;
    }
    if (player == gOv020_DuelInfo.localPlayer) {
        if (data_ov020_02282a4c.unk6E > count / 2) {
            Ov020_AddToDuelRecord(0x16, 1);
            Ov020_UpdateDuelRecordMax(0x17, Ov020_GetDuelRecord(0x16));
        } else {
            Ov020_SetDuelRecord(0x16, 0);
        }
    }
    return 1;
}
