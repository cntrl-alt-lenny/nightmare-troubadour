#include "../game/ov000_shared.h"

extern void Ov000_AddBrightPlanes(int screen, int planes);
extern void Ov000_SetBrightness(int screen, int brightness);

void func_ov000_021bf9b8(void) {
    Ov000_0225cf34 *fade = &data_ov000_02271db4;
    int distance;

    if (!fade->unk0_24) {
        return;
    }
    if (fade->unk0_0 == fade->unk0_4) {
        return;
    }
    if (fade->unk0_4 > fade->unk0_0) {
        fade->unk0_4 -= fade->unk0_8;
    } else {
        fade->unk0_4 += fade->unk0_8;
    }
    distance = fade->unk0_4 - fade->unk0_0;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance < fade->unk0_8) {
        fade->unk0_4 = fade->unk0_0;
    }
    Ov000_AddBrightPlanes(0, 0x1f);
    Ov000_SetBrightness(0, fade->unk0_4 >> 12);
}
