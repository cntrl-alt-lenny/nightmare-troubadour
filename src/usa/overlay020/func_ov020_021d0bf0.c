#include "../game/ov020_command.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_duel_link.h"
#include "../game/ov020_turn_view.h"

extern Ov020Command data_ov020_0227e458[];

extern int Ov020_IsScreenCommandBusy(int kind);
extern int func_ov020_021d0e00(void);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void func_ov020_021d0ee0(void);

int func_ov020_021d0bf0(void) {
    u32 i;

    if (Ov020_IsScreenCommandBusy(0) != 0) {
        return 1;
    }
    if (data_ov020_0227fc6c.linked != 0 && data_ov020_0227db50.reply.unk300_7) {
        return func_ov020_021d0e00();
    }
    switch (data_ov020_0227fc6c.unka44) {
    case 0:
        if (gOv020_CommandQueue.count == 0) {
            return 0;
        }
        Ov020_CopyDuelBytes(&gOv020_CommandQueue.current, data_ov020_0227e458, sizeof(Ov020Command));
        gOv020_CommandQueue.count--;
        for (i = 0; i < gOv020_CommandQueue.count; i++) {
            Ov020_CopyDuelBytes(&data_ov020_0227e458[i], &data_ov020_0227e458[i + 1], sizeof(Ov020Command));
        }
        data_ov020_0227db50.reply.unk300_8 = 1;
        gOv020_CommandQueue.active = 1;
        if (data_ov020_0227fc6c.linked != 0) {
            Ov020_SendLinkMessage(7, -1, &gOv020_CommandQueue.current, sizeof(Ov020Command));
            data_ov020_0227db50.reply.unk300_8 = 0;
        }
        gOv020_CommandQueue.step = 0;
        gOv020_CommandQueue.remaining = 0;
        data_ov020_0227fc6c.unka44++;
        /* fall through */
    case 1:
        func_ov020_021d0ee0();
        if (gOv020_CommandQueue.active != 0) {
            return 1;
        }
        data_ov020_0227fc6c.unka44++;
        /* fall through */
    case 2:
        if (!data_ov020_0227db50.reply.unk300_8) {
            return 1;
        }
        data_ov020_0227fc6c.unka44 = 0;
        if (gOv020_CommandQueue.count != 0) {
            return 1;
        }
        if (gOv020_DuelInfo.playerType[0] == 3 && gOv020_CommandQueue.active == 0) {
            Ov020_QueueStoredCommands(0);
            return 1;
        }
        return 0;
    }
    return 0;
}
