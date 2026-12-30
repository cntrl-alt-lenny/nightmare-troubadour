#include "../game/ov020_duel_info.h"
#include "../game/ov020_duel_link.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern u16 data_ov020_02280438[];

extern int func_ov020_022387c4(int player, int a, int b);
extern int func_ov020_02238698(int player, int opposing, int count);
extern int func_ov020_02238518(int player, int flag, int count);
extern int func_ov020_02238170(int player, int a, int b);
extern int func_ov020_02237d18(int player, int a);
extern int Ov020_RunShowOtherDeckRequest(int player);
extern int func_ov020_02239e54(int player, int excludeKey, int count);
extern int func_ov020_022398b4(int player, int a, int b);
extern int func_ov020_02239470(int player, int a);
extern int func_ov020_0223926c(int player, int options);
extern int func_ov020_02238d78(int player, int a);
extern int func_ov020_02238d70(int player);
extern int func_ov020_02239760(int player, int a, int b);
extern int func_ov020_022373c4(int player, int a, int b);
extern int func_ov020_0222b3f8(int player, int a);
extern int func_ov020_02237174(void);
extern int func_ov020_02236ffc(void);
extern int func_ov020_02238bf0(int player, int effectId, int amount);

int func_ov020_02236d5c(void) {
    int finished;

    if (data_ov020_0227f9cc.requestActive == 0) {
        return 0;
    }
    if (data_ov020_0227f9cc.requestRemote != 0 &&
            data_ov020_0227f9cc.requestPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) {
        finished = data_ov020_0227d8b0.reply.unk300_14;
    } else {
        switch (data_ov020_0227f9cc.requestKind) {
        case 1:
        case 2:
            finished = func_ov020_022387c4(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0], data_ov020_022803cc.requestValues[1]);
            break;
        case 3:
            finished = func_ov020_02238698(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0], data_ov020_022803cc.requestValues[1]);
            break;
        case 4:
            finished = func_ov020_02238518(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0], data_ov020_022803cc.requestValues[1]);
            break;
        case 5:
            finished = func_ov020_02238170(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0], data_ov020_022803cc.requestValues[1]);
            break;
        case 6:
            finished = func_ov020_02237d18(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0]);
            break;
        case 7:
            finished = Ov020_RunShowOtherDeckRequest(data_ov020_0227f9cc.requestPlayer);
            break;
        case 8:
            finished = func_ov020_02239e54(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0], data_ov020_022803cc.requestValues[1]);
            break;
        case 9:
            finished = func_ov020_022398b4(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0], data_ov020_022803cc.requestValues[1]);
            break;
        case 10:
            finished = func_ov020_02239470(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0]);
            break;
        case 11:
            finished = func_ov020_0223926c(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0]);
            break;
        case 12:
            finished = func_ov020_02238d78(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0]);
            break;
        case 13:
            finished = func_ov020_02238d70(data_ov020_0227f9cc.requestPlayer);
            break;
        case 14:
            finished = func_ov020_02239760(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0], data_ov020_022803cc.requestValues[1]);
            break;
        case 15:
            finished = func_ov020_022373c4(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0], data_ov020_022803cc.requestValues[1]);
            break;
        case 16:
            finished = func_ov020_0222b3f8(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0]);
            break;
        case 17:
            finished = func_ov020_02237174();
            break;
        case 18:
            finished = func_ov020_02236ffc();
            break;
        case 19:
            finished = func_ov020_02238bf0(data_ov020_0227f9cc.requestPlayer,
                    data_ov020_022803cc.requestValues[0], data_ov020_022803cc.requestValues[1]);
            break;
        default:
            return 1;
        }
    }
    if (finished != 0) {
        if (data_ov020_0227f9cc.requestRemote != 0 &&
                data_ov020_0227f9cc.requestPlayer == gOv020_DuelInfo.localPlayer) {
            Ov020_SendLinkMessage(0x1e, -1, data_ov020_02280438, 0x10);
        }
        data_ov020_0227f9cc.requestActive = 0;
    }
    return 1;
}
