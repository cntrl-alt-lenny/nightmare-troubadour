typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    int unk0;
    u8 pad4[0x158 - 4];
    Ov020CardWord unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa04];
    int unka04;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];

extern void func_ov020_02238d8c(int player, int effectId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021c5f0c(int player, u32 cardId);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(const char *text);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021daea0(int player, int copy);
extern void Ov020_QueueSetLifePoints(int player, int lifePoints);

int Ov020_ResolveYuJoFriendship(Ov020Effect *effect) {
    char text[0x100];
    int handIndex;
    int lifePoints;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        func_ov020_02238d8c(1 - effect->player, effect->id);
        return 0x7f;
    case 0x7f:
        if (data_ov020_02282a4c.unk6c != 0) {
            return 0x78;
        }
        Ov020_QueueCommand((u16)((effect->player ? 0x8000 : 0) | 0x5c), 0, 0, 0);
        return 0x7e;
    case 0x7e:
        if (func_ov020_021c5f0c(effect->player, 0x167b) >= 0) {
            Ov020_FormatText(text, 0x12b, Card_GetName(0x167b));
            Ov020_AskYesNo(text);
            return 0x7d;
        }
        func_ov020_021b8a00(effect->player, 0x12c);
        return 0;
    case 0x7d:
        if (data_ov020_0228204c.unka04 == 0) {
            return 0;
        }
        handIndex = func_ov020_021c5f0c(effect->player, 0x167b);
        func_ov020_021daea0(effect->player,
                data_ov020_0228104c[effect->player & 1].unk158[handIndex].unk0_22 * 2
                        + data_ov020_0228104c[effect->player & 1].unk158[handIndex].unk0_13);
        return 0x78;
    case 0x78:
        Ov020_QueueCommand((u16)((effect->player ? 0x8000 : 0) | 0x5c), 1, 0, 0);
        lifePoints = (data_ov020_0228104c[0].unk0 + data_ov020_0228104c[1].unk0 + 1) >> 1;
        Ov020_QueueSetLifePoints(1 - effect->player, lifePoints);
        Ov020_QueueSetLifePoints(effect->player, lifePoints);
        return 0;
    }
    return 0;
}
