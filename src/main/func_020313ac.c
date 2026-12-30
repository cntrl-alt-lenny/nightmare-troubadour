#include "game/sound_load.h"
extern unsigned int *data_021ac2ac;
extern SoundBlock **data_021ac2a8;
extern short data_02093678;
extern unsigned int *data_021ac2a4;

void func_020313ac(SoundLoadRequest *p) {
    data_021ac2ac = p->unk18;
    data_021ac2a8 = p->unk38;
    p->unk18[0] = 0xffff;
    *data_021ac2a8 = 0;
    data_02093678 = 0;
    data_021ac2a4 = &p->unk08;
    p->unk08 = 0;
}
