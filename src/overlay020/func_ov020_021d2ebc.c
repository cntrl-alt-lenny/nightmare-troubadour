#include "game/ov020_command.h"

typedef struct {
    u8 pad0[0x300];
    u32 unk300;
    u8 pad304[0x38];
    u8 unk33c;
} Unk_0227ff30;

extern Unk_0227ff30 data_ov020_0227ff30;
extern struct Ov020Command data_ov020_02280264;
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void func_ov020_021d2f9c(void);
extern void Ov020_SendShortLinkMessage(int message, int first, int second, int third);

int func_ov020_021d2ebc(void) {
    switch (data_ov020_0227ff30.unk33c) {
    case 0:
        Ov020_CopyDuelBytes(&gOv020_CommandQueue.current, &data_ov020_02280264, sizeof(struct Ov020Command));
        gOv020_CommandQueue.active = 1;
        gOv020_CommandQueue.step = 0;
        data_ov020_0227ff30.unk33c++;
        /* fall through */
    case 1:
        func_ov020_021d2f9c();
        if (gOv020_CommandQueue.active != 0) {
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
