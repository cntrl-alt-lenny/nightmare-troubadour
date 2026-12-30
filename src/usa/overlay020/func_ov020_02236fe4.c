#include "../game/ov020_duel_info.h"
#include "../game/ov020_duel_link.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern u16 data_ov020_022806d8[];

extern int func_ov020_02238a4c(int player, int a, int b);
extern int func_ov020_02238920(int player, int opposing, int count);
extern int func_ov020_022387a0(int player, int flag, int count);
extern int func_ov020_022383f8(int player, int a, int b);
extern int func_ov020_02237fa0(int player, int a);
extern int Ov020_RunShowOtherDeckRequest(int player);
extern int func_ov020_0223a0dc(int player, int excludeKey, int count);
extern int func_ov020_02239b3c(int player, int a, int b);
extern int func_ov020_022396f8(int player, int a);
extern int func_ov020_022394f4(int player, int options);
extern int func_ov020_02239000(int player, int a);
extern int func_ov020_02238ff8(int player);
extern int func_ov020_022399e8(int player, int a, int b);
extern int func_ov020_0223764c(int player, int a, int b);
extern int func_ov020_0222b680(int player, int a);
extern int func_ov020_022373fc(void);
extern int func_ov020_02237284(void);
extern int func_ov020_02238e78(int player, int effectId, int amount);

int func_ov020_02236fe4(void) {
    int finished;

    if (data_ov020_0227fc6c.requestActive == 0) {
        return 0;
    }
    if (data_ov020_0227fc6c.requestRemote != 0 &&
            data_ov020_0227fc6c.requestPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) {
        finished = data_ov020_0227db50.reply.unk300_14;
    } else {
        switch (data_ov020_0227fc6c.requestKind) {
        case 1:
        case 2:
            finished = func_ov020_02238a4c(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0], data_ov020_0228066c.requestValues[1]);
            break;
        case 3:
            finished = func_ov020_02238920(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0], data_ov020_0228066c.requestValues[1]);
            break;
        case 4:
            finished = func_ov020_022387a0(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0], data_ov020_0228066c.requestValues[1]);
            break;
        case 5:
            finished = func_ov020_022383f8(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0], data_ov020_0228066c.requestValues[1]);
            break;
        case 6:
            finished = func_ov020_02237fa0(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0]);
            break;
        case 7:
            finished = Ov020_RunShowOtherDeckRequest(data_ov020_0227fc6c.requestPlayer);
            break;
        case 8:
            finished = func_ov020_0223a0dc(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0], data_ov020_0228066c.requestValues[1]);
            break;
        case 9:
            finished = func_ov020_02239b3c(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0], data_ov020_0228066c.requestValues[1]);
            break;
        case 10:
            finished = func_ov020_022396f8(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0]);
            break;
        case 11:
            finished = func_ov020_022394f4(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0]);
            break;
        case 12:
            finished = func_ov020_02239000(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0]);
            break;
        case 13:
            finished = func_ov020_02238ff8(data_ov020_0227fc6c.requestPlayer);
            break;
        case 14:
            finished = func_ov020_022399e8(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0], data_ov020_0228066c.requestValues[1]);
            break;
        case 15:
            finished = func_ov020_0223764c(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0], data_ov020_0228066c.requestValues[1]);
            break;
        case 16:
            finished = func_ov020_0222b680(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0]);
            break;
        case 17:
            finished = func_ov020_022373fc();
            break;
        case 18:
            finished = func_ov020_02237284();
            break;
        case 19:
            finished = func_ov020_02238e78(data_ov020_0227fc6c.requestPlayer,
                    data_ov020_0228066c.requestValues[0], data_ov020_0228066c.requestValues[1]);
            break;
        default:
            return 1;
        }
    }
    if (finished != 0) {
        if (data_ov020_0227fc6c.requestRemote != 0 &&
                data_ov020_0227fc6c.requestPlayer == gOv020_DuelInfo.localPlayer) {
            Ov020_SendLinkMessage(0x1e, -1, data_ov020_022806d8, 0x10);
        }
        data_ov020_0227fc6c.requestActive = 0;
    }
    return 1;
}
