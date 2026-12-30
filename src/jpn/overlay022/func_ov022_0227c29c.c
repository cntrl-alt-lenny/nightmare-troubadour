#include <nitro/os_format.h>
#include <runtime/string.h>
#include <nitro/mi.h>
#include "../game/card_text.h"
#include "../game/script_load_request.h"

typedef struct {
    int unk0;
    int unk4;
} CardTextStateView;

extern const char data_ov022_0227cb3c[];

extern int func_0201f548(ScriptLoadRequest *request);
extern void func_02028a70(int card);

void func_ov022_0227c29c(int card) {
    if (((CardTextStateView *)CardText_GetState())->unk0 == 0) {
        return;
    }
    if (card != ((CardTextStateView *)CardText_GetState())->unk4) {
        char path[0x20];
        ScriptLoadRequest request;

        OS_SPrintf(path, data_ov022_0227cb3c, card);
        MI_CpuClear32(&request, sizeof(request));
        strcpy(request.name, path);
        request.texture = 0x10000;
        request.palette = 0x1000;
        func_0201f548(&request);
    }
    func_02028a70(card);
}
