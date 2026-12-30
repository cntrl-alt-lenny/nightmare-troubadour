#include <nitro/os_format.h>
#include <runtime/string.h>
#include "game/memory_clear.h"
#include "game/card_text.h"

typedef struct {
    int unk0;
    int unk4;
} CardTextStateView;

typedef struct {
    int unk0;
    char unk4[0x20];
    int unk24;
    int unk28;
    char pad2c[0x10];
} UnkRequest;

extern const char data_ov022_02267e08[];

extern int func_0201f738(UnkRequest *request);
extern void func_02028c58(int card);

void func_ov022_02267528(int card) {
    if (((CardTextStateView *)CardText_GetState())->unk0 == 0) {
        return;
    }
    if (card != ((CardTextStateView *)CardText_GetState())->unk4) {
        char path[0x20];
        UnkRequest request;

        OS_SPrintf(path, data_ov022_02267e08, card);
        MI_CpuClear32(&request, sizeof(request));
        strcpy(request.unk4, path);
        request.unk24 = 0x10000;
        request.unk28 = 0x1000;
        func_0201f738(&request);
    }
    func_02028c58(card);
}
