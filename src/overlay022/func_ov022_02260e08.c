#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[4];
    int unk48;
    char pad4c[0x2c];
    int unk78;
    char pad7c[0x152c];
    u16 unk15a8[0xe0];
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

typedef struct SoundEntry SoundEntry;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Unk02094c60 data_02094c60;

extern int func_ov022_02261378(void);
extern void Wireless_Search(void);
extern void Wireless_SetActivity(int value);
extern void Touch_GetPoint(int *x, int *y);
extern u32 func_02006590(void);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern void func_ov022_0226170c(int arg0, int arg1);
extern u16 *G2S_GetBG2ScrPtr(void);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern unsigned short *G2S_GetBG1ScrPtr(void);

void func_ov022_02260e08(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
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
