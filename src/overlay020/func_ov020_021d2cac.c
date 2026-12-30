typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} UnkCommand;

typedef struct {
    UnkCommand current;
    u8 pad8[0x800];
    u32 unk808;
    int unk80c;
    int unk810;
    int unk814;
} UnkCommandQueue;

typedef struct {
    u8 pad0[0x9c8];
    int unk9C8;
    u8 pad9CC[0xa44 - 0x9cc];
    int unkA44;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 7;
    u32 unk300_7 : 1;
    u32 unk300_8 : 1;
    u32 unk300_9 : 23;
} Unk_0227ff30;

typedef struct {
    int unk0;
    int localPlayer;
    int unk8;
} Ov020DuelInfo;

extern UnkCommandQueue gOv020_CommandQueue;
extern UnkCommand data_ov020_02280838[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_0227ff30 data_ov020_0227ff30;
extern Ov020DuelInfo gOv020_DuelInfo;

extern int Ov020_IsScreenCommandBusy(int kind);
extern int func_ov020_021d2ebc(void);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);
extern void func_ov020_021d2f9c(void);
extern void Ov020_QueueStoredCommands(int allCommands);

int func_ov020_021d2cac(void) {
    u32 i;

    if (Ov020_IsScreenCommandBusy(0) != 0) {
        return 1;
    }
    if (data_ov020_0228204c.unk9C8 != 0 && data_ov020_0227ff30.unk300_7) {
        return func_ov020_021d2ebc();
    }
    switch (data_ov020_0228204c.unkA44) {
    case 0:
        if (gOv020_CommandQueue.unk808 == 0) {
            return 0;
        }
        Ov020_CopyDuelBytes(&gOv020_CommandQueue.current, data_ov020_02280838, sizeof(UnkCommand));
        gOv020_CommandQueue.unk808--;
        for (i = 0; i < gOv020_CommandQueue.unk808; i++) {
            Ov020_CopyDuelBytes(&data_ov020_02280838[i], &data_ov020_02280838[i + 1], sizeof(UnkCommand));
        }
        data_ov020_0227ff30.unk300_8 = 1;
        gOv020_CommandQueue.unk80c = 1;
        if (data_ov020_0228204c.unk9C8 != 0) {
            Ov020_SendLinkMessage(7, -1, &gOv020_CommandQueue.current, sizeof(UnkCommand));
            data_ov020_0227ff30.unk300_8 = 0;
        }
        gOv020_CommandQueue.unk810 = 0;
        gOv020_CommandQueue.unk814 = 0;
        data_ov020_0228204c.unkA44++;
        /* fall through */
    case 1:
        func_ov020_021d2f9c();
        if (gOv020_CommandQueue.unk80c != 0) {
            return 1;
        }
        data_ov020_0228204c.unkA44++;
        /* fall through */
    case 2:
        if (!data_ov020_0227ff30.unk300_8) {
            return 1;
        }
        data_ov020_0228204c.unkA44 = 0;
        if (gOv020_CommandQueue.unk808 != 0) {
            return 1;
        }
        if (gOv020_DuelInfo.unk8 == 3 && gOv020_CommandQueue.unk80c == 0) {
            Ov020_QueueStoredCommands(0);
            return 1;
        }
        return 0;
    }
    return 0;
}
