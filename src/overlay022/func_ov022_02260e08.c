#include "game/memory_clear.h"
#include "game/scene2d.h"
#include "game/ov022_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry SoundEntry;

extern int func_ov022_02261378(void);
extern void Wireless_Search(void);
extern void Wireless_SetActivity(int value);
extern void Touch_GetPoint(int *x, int *y);
extern u32 func_02006590(void);
extern void func_ov022_0226170c(int arg0, int arg1);
extern u16 *G2S_GetBG2ScrPtr(void);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern unsigned short *G2S_GetBG1ScrPtr(void);

void func_ov022_02260e08(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    int pressed;
    int x, y;

    pressed = func_ov022_02261378();
    if (pressed != 0) {
        Wireless_Search();
        Wireless_SetActivity(0);
    } else {
        Touch_GetPoint(&x, &y);
        if ((y < 0xa0 && func_02006590() != 0) || (data_02094c60.unk44 & 1)) {
            pressed = 1;
            scene->unk40 = 9;
            Sound_PlayEffect(0x42, -1, 0, pressed);
        }
    }
    func_ov022_0226170c(5, pressed);
    if (scene->unk78 == 0) {
        return;
    }
    MIi_CpuCopyFast(scene->unk15a8, G2S_GetBG2ScrPtr(), 0x1c0);
    MI_CpuClearFast(G2S_GetBG2ScrPtr() + 0xe0, 0x340);
    MI_CpuClearFast(G2S_GetBG1ScrPtr() + 0xe0, 0x180);
    scene->unk78 = 0;
}
