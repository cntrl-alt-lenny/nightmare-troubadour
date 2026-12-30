#include "../game/sound_load.h"
extern short data_021a9d40;
extern void func_0202cfec(int a, int b, int c);
extern void func_0202f24c(SoundLoadRequest *request);

void func_0202e39c(SoundEntry *p) {
    if ((data_021a9d84[p->id & 0xffff].unk1 >> 4) != 0) {
        data_021a9d40--;
        if (data_021a9d40 <= 0) {
            data_021a9d40 = 0;
            func_0202cfec(0, 0x7f, 8);
        }
    }
    func_0202f24c(p->unk0);
}
