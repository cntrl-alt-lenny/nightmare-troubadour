#include <nitro/os_format.h>
#include <runtime/string.h>
#include "game/card_text.h"
#include "game/main_shared.h"
#include "game/memory_clear.h"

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

extern const char data_ov020_0227f550[];

extern int func_0201f738(UnkRequest *request);
extern void func_02028c58(int card);
extern void func_02028be4(void);

void func_ov020_0226ebcc(void *self, int card) {
    if (((CardTextStateView *)CardText_GetState())->unk0 == 0) {
        return;
    }
    if (card != ((CardTextStateView *)CardText_GetState())->unk4) {
        char path[0x20];
        UnkRequest request;

        OS_SPrintf(path, data_ov020_0227f550, card);
        MI_CpuClear32(&request, sizeof(request));
        strcpy(request.unk4, path);
        request.unk24 = 0x17000;
        request.unk28 = 0;
        func_0201f738(&request);
    }
    func_02028c58(card);
    if ((data_02094c60.unk44 & 0x300) == 0) {
        return;
    }
    func_02028be4();
}
