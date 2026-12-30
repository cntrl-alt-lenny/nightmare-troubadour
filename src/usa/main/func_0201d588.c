#include "game/wm_parent_info.h"
#include "game/wm_records.h"
typedef int BOOL;
typedef unsigned short u16;

typedef void (*TraceFunc)(const char *format, ...);

extern int gWhState;
extern TraceFunc gWhLog;
extern WmParentBuffer gWhParentInfo;
extern const char data_02068b94[];

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern void func_0201d3d4(WmEvent *event);
extern int func_02052ec4(WmCallback callback, unsigned short *parent, void *unk8,
                         unsigned int unkc, unsigned short unk10);

BOOL func_0201d588(void) {
    int result;

    if (gWhState == 4 || gWhState == 5 || gWhState == 6) {
        if (gWhLog) {
            gWhLog(data_02068b94);
        }
        return 1;
    }
    Wh_SetState(3);
    result = func_02052ec4(func_0201d3d4, gWhParentInfo.unk00, 0, 1, 0);
    if (result == 2) {
        return 1;
    }
    Wh_SetError(result);
    return 0;
}
