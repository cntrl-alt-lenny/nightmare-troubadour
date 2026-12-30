typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0x298];
    Unk_Card unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    u32 unkA04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern int func_ov020_021bfa10(int player, int cardId);
extern int func_ov020_021d46c0(int player, Unk_Card *card);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(char *text);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSearchDeckForMoreCopies(Ov020Effect *effect) {
    char text[0x100];

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        data_ov020_02280274.unk4a4 = 2;
        return 0x7f;
    case 0x7f: {
        int idx = func_ov020_021bfa10(effect->player, effect->id);
        if (idx >= 0) {
            int player = effect->player;
            if (func_ov020_021d46c0(player, &data_ov020_0228104c[player & 1].unk298[idx])) {
                data_ov020_02280274.unk4a4--;
                return data_ov020_02280274.unk4a4 > 0 ? 0x7e : 0x64;
            }
        }
        return 0x6f;
    }
    case 0x7e:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) <= 0) {
            return 0x64;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.unkA04 = 1;
            return 0x7d;
        }
        Ov020_FormatText(text, 0x1c, Card_GetName(0x114f));
        Ov020_AskYesNo(text);
        return 0x7d;
    case 0x7d:
        return data_ov020_0228204c.unkA04 != 0 ? 0x7f : 0x64;
    case 0x6f:
        func_ov020_02238da8(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 0xa;
    }
    return 0;
}
