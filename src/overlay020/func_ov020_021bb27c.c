typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u8 pad2[0x16];
} Ov020Effect;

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
    u8 pad9[3];
    u16 unkC[3];
    u16 unk12;
    u8 unk14;
} Ov020Summon;

typedef struct {
    int randomSeed;
    int localPlayer;
    u8 pad8[0x1e4 - 0x8];
    int unk1E4;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9c0];
    int unk9C0;
    u8 pad9C4[0x9cc - 0x9c4];
    int unk9CC;
    u8 pad9D0[0xa28 - 0x9d0];
    int unkA28;
    u8 padA2C[0xa48 - 0xa2c];
    int unkA48;
} Unk_0228204c;

typedef struct {
    u16 message;
    u16 args[0x17f];
    u32 unk300_0 : 3;
    u32 unk300_3 : 1;
    u32 unk300_4 : 1;
    u32 unk300_5 : 1;
    u32 unk300_6 : 1;
    u32 unk300_7 : 1;
    u32 unk300_8 : 1;
    u32 unk300_9 : 1;
    u32 unk300_10 : 1;
    u32 unk300_11 : 3;
    u32 unk300_14 : 1;
    u32 unk300_15 : 1;
    u32 unk300_16 : 1;
    u32 unk300_17 : 1;
    u32 unk300_18 : 1;
    u32 unk300_19 : 1;
    u32 unk300_20 : 12;
    u8 pad304[0x33d - 0x304];
    u8 unk33D;
    u8 unk33E;
    u8 unk33F;
} Unk_0227ff30;

typedef struct {
    u8 pad0[0x494];
    int unk494;
    u8 pad498[0x4a0 - 0x498];
    int unk4A0;
    u8 pad4A4[0x4c8 - 0x4a4];
    int unk4C8;
    u8 pad4CC[4];
    u8 unk4D0[0x20];
    u32 unk4F0[0x24];
    int unk580;
    u8 pad584[4];
    int unk588;
    int unk58C;
    int unk590;
} UnkState;

typedef struct {
    u8 pad0[0x1c];
    u16 unk1C;
    u8 pad1E[0x40 - 0x1e];
    u16 unk40;
    u16 unk42;
} Unk_02280230;

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
} Unk_02280674;

extern Unk_0227ff30 data_ov020_0227ff30;
extern u16 data_ov020_0227ff32[];
extern u16 data_ov020_0227ff34[];
extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern int gOv020_PlayerTypes[];
extern Ov020Summon data_ov020_0227f840;
extern UnkState data_ov020_02280274;
extern Ov020Effect data_ov020_02280574[];
extern u16 data_ov020_02282ab8[];
extern Unk_02280230 data_ov020_02280230;
extern Ov020Effect data_ov020_02280234;
extern Unk_02280674 data_ov020_02280674;

extern int func_ov020_02256e24(void *message);
extern int func_ov020_02256e00(void);
extern int func_ov020_021bb26c(void);
extern void Ov020_AdjustLinkMessageBalance(int message, int sent);
extern void Ov020_SendShortLinkMessage(int message, int first, int second, int third);
extern int Ov020_ShowResultPrompt(void);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void func_ov020_0224149c(void);
extern void func_ov020_02220e5c(int event, u32 details);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021da980(void);
extern void Ov020_EndEventGroup(void);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern void func_ov020_021bab9c(Ov020Effect *effect);
extern void func_ov020_021e0530(int queue, u32 trigger, int copy, u32 value);
extern void func_ov020_02239010(int player, int arg1, const void *src, int size);
extern void func_ov020_021d38dc(int arg0, int arg1, int arg2, int arg3);

typedef struct {
    u16 player;
    u16 slot;
    u16 index;
} TargetPayload;

int func_ov020_021bb27c(void) {
    int size;
    int i;
    u16 *payload;
    int count;
    Ov020Effect *effect;
    const TargetPayload *target;

    if (data_ov020_0227ff30.unk300_5) {
        return 1;
    }
    data_ov020_0227ff30.message = 0;
    size = func_ov020_02256e24(&data_ov020_0227ff30);
    if (size == 0) {
        if (func_ov020_02256e00() == 0 || func_ov020_021bb26c() != 0) {
            data_ov020_0228204c.unk9CC = 1;
            return 0;
        }
        return 1;
    }
    Ov020_AdjustLinkMessageBalance(data_ov020_0227ff30.message, 0);
    switch (data_ov020_0227ff30.message) {
    case 0:
        return 1;
    case 2:
        data_ov020_0227ff30.unk300_5 = 1;
        gOv020_DuelInfo.unk1E4 = data_ov020_0228204c.unk9C0 =
            data_ov020_0227ff30.args[0] < 3 ? 3 - data_ov020_0227ff30.args[0] : 3;
        Ov020_SendShortLinkMessage(3, 0, 0, 0);
        if (gOv020_PlayerTypes[gOv020_DuelInfo.localPlayer] != 1) {
            Ov020_ShowResultPrompt();
        }
        return 1;
    case 3:
        data_ov020_0227ff30.unk300_5 = 1;
        return 1;
    case 21:
        Ov020_CopyDuelBytes(&data_ov020_0227f840, data_ov020_0227ff32, sizeof(Ov020Summon));
        func_ov020_0224149c();
        return 1;
    case 22:
        data_ov020_0227ff30.unk300_6 = 1;
        return 1;
    case 9:
        func_ov020_02220e5c(data_ov020_0227ff30.args[0],
                data_ov020_0227ff30.args[1] | (data_ov020_0227ff30.args[2] << 16));
        return 1;
    case 10:
        switch (data_ov020_0227ff30.args[0]) {
        case 1:
            Ov020_BeginEventGroup();
            break;
        case 2:
            func_ov020_021da980();
            break;
        case 0:
            Ov020_EndEventGroup();
            break;
        }
        return 1;
    case 12:
        data_ov020_02280274.unk590 = 0;
        data_ov020_02280274.unk588 = 0;
        data_ov020_02280274.unk58C = 0;
        data_ov020_0227ff30.unk300_9 = 1;
    case 11:
        payload = data_ov020_0227ff32;
        count = data_ov020_0227ff30.args[0];
        payload++;
        data_ov020_02280274.unk4C8 = count;
        for (i = 0; i < count; i++) {
            data_ov020_02280274.unk4D0[i] = payload[0];
            data_ov020_02280274.unk4F0[i] = payload[1] | (payload[2] << 16);
            payload += 3;
        }
        return 1;
    case 13:
        data_ov020_0227ff30.unk300_10 = 1;
        return 1;
    case 14:
        data_ov020_0228204c.unkA28 = gOv020_DuelInfo.localPlayer ^ 1;
        target = (const TargetPayload *)data_ov020_0227ff32;
        func_ov020_0222c098(target->player, target->slot, target->index, 3);
        data_ov020_02280274.unk580 = 1;
        data_ov020_0227ff30.unk300_10 = 1;
        return 1;
    case 18:
        effect = &data_ov020_02280574[data_ov020_0227ff30.args[0]];
        Ov020_CopyDuelBytes(effect, data_ov020_0227ff34, sizeof(Ov020Effect));
        func_ov020_021bab9c(effect);
        return 1;
    case 19:
        data_ov020_02280274.unk590 = data_ov020_0227ff30.args[0];
        return 1;
    case 20:
        func_ov020_021e0530(data_ov020_0227ff30.args[0],
                data_ov020_0227ff30.args[1] | (data_ov020_0227ff30.args[2] << 16),
                data_ov020_0227ff30.args[5],
                data_ov020_0227ff30.args[3] | (data_ov020_0227ff30.args[4] << 16));
        return 1;
    case 15:
        data_ov020_02280274.unk590 = data_ov020_0227ff30.args[0];
        data_ov020_02280274.unk58C = 1;
        data_ov020_02280274.unk588 = 0;
        data_ov020_0227ff30.unk300_9 = 1;
        return 1;
    case 16:
        data_ov020_0227ff30.unk300_10 = 1;
        return 1;
    case 17:
        data_ov020_0228204c.unkA28 = gOv020_DuelInfo.localPlayer ^ 1;
        target = (const TargetPayload *)data_ov020_0227ff32;
        func_ov020_0222c098(target->player, target->slot, target->index, 3);
        data_ov020_02280274.unk580 = 1;
        data_ov020_0227ff30.unk300_10 = 1;
        return 1;
    case 29:
        func_ov020_02239010(gOv020_DuelInfo.localPlayer, data_ov020_0227ff30.args[0],
                data_ov020_0227ff34, 8);
        data_ov020_0228204c.unkA48 = 1;
        return 1;
    case 30:
        Ov020_CopyDuelBytes(data_ov020_02282ab8, data_ov020_0227ff32, 0x10);
        data_ov020_0227ff30.unk300_14 = 1;
        return 1;
    case 27:
        data_ov020_02280230.unk1C = 0;
        Ov020_CopyDuelBytes(&data_ov020_02280234, data_ov020_0227ff32, size);
        data_ov020_0227ff30.unk33D = 0;
        data_ov020_0227ff30.unk300_17 = 1;
        return 1;
    case 28:
        data_ov020_0227ff30.unk300_18 = 1;
        Ov020_CopyDuelBytes(&data_ov020_02280574[data_ov020_02280274.unk494],
                data_ov020_0227ff32, sizeof(Ov020Effect));
        return 1;
    case 25:
        data_ov020_02280230.unk1C = 0;
        Ov020_CopyDuelBytes(&data_ov020_02280234, data_ov020_0227ff32, size);
        data_ov020_0227ff30.unk33E = 0;
        data_ov020_0227ff30.unk300_15 = 1;
        return 1;
    case 26:
        data_ov020_0227ff30.unk300_16 = 1;
        Ov020_CopyDuelBytes(&data_ov020_02280574[data_ov020_02280274.unk494],
                data_ov020_0227ff32, sizeof(Ov020Effect));
        return 1;
    case 23:
        data_ov020_02280230.unk42 = data_ov020_0227ff30.args[0];
        data_ov020_02280230.unk40 = data_ov020_02280230.unk42 > 1 ? 1 : 0;
        Ov020_CopyDuelBytes(&data_ov020_02280234, data_ov020_0227ff34, 2 * sizeof(Ov020Effect));
        data_ov020_0227ff30.unk33F = 0;
        data_ov020_0227ff30.unk300_19 = 1;
        return 1;
    case 24:
        payload = data_ov020_0227ff32;
        data_ov020_02280274.unk4A0 = 0;
        Ov020_CopyDuelBytes(&data_ov020_02280574[data_ov020_02280674.unk80 - 1], payload,
                sizeof(Ov020Effect));
        if (data_ov020_02280674.unk80 > 1) {
            Ov020_CopyDuelBytes(&data_ov020_02280574[data_ov020_02280674.unk80 - 2], payload + 12,
                    sizeof(Ov020Effect));
        }
        return 1;
    case 4:
        data_ov020_0227ff30.unk300_3 = 1;
        return 1;
    case 5:
        gOv020_DuelInfo.randomSeed = (data_ov020_0227ff30.args[1] << 16) + data_ov020_0227ff30.args[0];
        data_ov020_0227ff30.unk300_4 = 1;
        return 1;
    case 6:
        return 1;
    case 7:
        func_ov020_021d38dc(data_ov020_0227ff30.args[0], data_ov020_0227ff30.args[1],
                data_ov020_0227ff30.args[2], data_ov020_0227ff30.args[3]);
        return 1;
    case 8:
        data_ov020_0227ff30.unk300_8 = 1;
        return 1;
    case 1:
        data_ov020_0228204c.unk9CC = 1;
        return 0;
    default:
        Ov020_SendShortLinkMessage(1, 0, 0, 0);
        data_ov020_0228204c.unk9CC = 1;
        return 0;
    }
}
