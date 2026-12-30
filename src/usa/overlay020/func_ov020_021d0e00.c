#include "../game/ov020_command.h"
#include "../game/ov020_duel_link.h"

extern struct Ov020Command data_ov020_0227de84;
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void func_ov020_021d0ee0(void);

int func_ov020_021d0e00(void) {
    switch (data_ov020_0227db50.reply.unk33c) {
    case 0:
        Ov020_CopyDuelBytes(&gOv020_CommandQueue.current, &data_ov020_0227de84, sizeof(struct Ov020Command));
        gOv020_CommandQueue.active = 1;
        gOv020_CommandQueue.step = 0;
        data_ov020_0227db50.reply.unk33c++;
        /* fall through */
    case 1:
        func_ov020_021d0ee0();
        if (gOv020_CommandQueue.active != 0) {
            return 1;
        }
        data_ov020_0227db50.reply.unk33c++;
        /* fall through */
    case 2:
        Ov020_SendShortLinkMessage(8, 0, 0, 0);
        data_ov020_0227db50.reply.unk300 &= ~0x80;
        return 1;
    }
    return 1;
}
