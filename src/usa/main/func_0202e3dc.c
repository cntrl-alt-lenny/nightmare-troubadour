#include "../game/sound_load.h"
extern short data_021a9e40;
extern void func_0202d02c(int a, int b, int c);
extern void func_0202f28c(SoundLoadRequest *request);

void func_0202e3dc(SoundEntry *p) {
    if ((data_021a9e84[p->id & 0xffff].unk1 >> 4) != 0) {
        data_021a9e40--;
        if (data_021a9e40 <= 0) {
            data_021a9e40 = 0;
            func_0202d02c(0, 0x7f, 8);
        }
    }
    func_0202f28c(p->unk0);
}
