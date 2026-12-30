#include "game/sound_load.h"
extern short data_021ab700;
extern void func_0202d31c(int a, int b, int c);
extern void func_0202f798(SoundLoadRequest *request);

void func_0202e7a0(SoundEntry *p) {
    if ((data_021ab734[p->id & 0xffff].unk1 >> 4) != 0) {
        data_021ab700--;
        if (data_021ab700 <= 0) {
            data_021ab700 = 0;
            func_0202d31c(0, 0x7f, 8);
        }
    }
    func_0202f798(p->unk0);
}
