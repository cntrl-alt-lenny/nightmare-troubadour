#include "../game/script_load_request.h"
#include <nitro/os_format.h>
#include <runtime/string.h>
#include "../game/card_text.h"
#include "../game/main_shared.h"
#include <nitro/mi.h>

typedef struct {
    int unk0;
    int unk4;
} CardTextStateView;

extern const char data_ov020_0227ced8[];

extern int func_0201f548(ScriptLoadRequest *request);
extern void func_02028a70(int card);
extern void func_020289fc(void);

void func_ov020_0226c5c4(void *self, int card) {
    if (((CardTextStateView *)CardText_GetState())->unk0 == 0) {
        return;
    }
    if (card != ((CardTextStateView *)CardText_GetState())->unk4) {
        char path[0x20];
        ScriptLoadRequest request;

        OS_SPrintf(path, data_ov020_0227ced8, card);
        MI_CpuClear32(&request, sizeof(request));
        strcpy(request.name, path);
        request.texture = 0x17000;
        request.palette = 0;
        func_0201f548(&request);
    }
    func_02028a70(card);
    if ((data_02093340.unk44 & 0x300) == 0) {
        return;
    }
    func_020289fc();
}
