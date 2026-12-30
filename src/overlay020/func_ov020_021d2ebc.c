typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Ov020Command {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
};

typedef struct {
    struct Ov020Command unk0;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

typedef struct {
    u8 pad0[0x300];
    u32 unk300;
    u8 pad304[0x38];
    u8 unk33c;
} Unk_0227ff30;

extern Unk_0227ff30 data_ov020_0227ff30;
extern UnkCommandQueue gOv020_CommandQueue;
extern struct Ov020Command data_ov020_02280264;
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void func_ov020_021d2f9c(void);
extern void Ov020_SendShortLinkMessage(int message, int first, int second, int third);

int func_ov020_021d2ebc(void) {
    switch (data_ov020_0227ff30.unk33c) {
    case 0:
        Ov020_CopyDuelBytes(&gOv020_CommandQueue.unk0, &data_ov020_02280264, sizeof(struct Ov020Command));
        gOv020_CommandQueue.unk80c = 1;
        gOv020_CommandQueue.unk810 = 0;
        data_ov020_0227ff30.unk33c++;
        /* fall through */
    case 1:
        func_ov020_021d2f9c();
        if (gOv020_CommandQueue.unk80c != 0) {
            return 1;
        }
        data_ov020_0227ff30.unk33c++;
        /* fall through */
    case 2:
        Ov020_SendShortLinkMessage(8, 0, 0, 0);
        data_ov020_0227ff30.unk300 &= ~0x80;
        return 1;
    }
    return 1;
}
