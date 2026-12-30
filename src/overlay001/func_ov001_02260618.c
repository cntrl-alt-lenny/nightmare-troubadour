#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/ov001_shared.h"

typedef struct {
    int unk0;
    char pad4[0x184];
    Ov000_02279324 unk188;
    char pad196[0xa1d2];
    int unka368;
    int unka36c;
    int unka370;
    char pada374[0x1b10];
    unsigned int unkbe84;
    char padbe88[0x10];
    unsigned int unkbe98;
} UnkOv001;

struct SoundEntry;

extern Ov001_022661e8 data_ov001_022661e8;
extern UnkOv001 data_ov001_022631e8;
extern Ov000_02279324 data_ov001_02263370;
extern Main_02094c60 data_02094c60;

extern void func_ov000_021b6b54(Ov000_02279324 *bar);
extern void func_ov000_021b6b34(Ov000_02279324 *bar);
extern int func_ov000_021b6bc8(void *list);
extern void func_ov000_021b6bc0(void *list, int value);

void func_ov001_02260618(void) {
    UnkOv001 *work = &data_ov001_022631e8;
    Ov000_02279324 *bar = &data_ov001_02263370;
    unsigned int index;

    if (data_ov001_022661e8.unke8c != 0) {
        return;
    }
    if (data_02094c60.unk46 & 0xf0) {
        if (data_02094c60.unk46 & 0x40) {
            if (work->unkbe84 != 0) {
                work->unkbe84--;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x80) {
            if (work->unkbe84 < work->unkbe98 - 1) {
                work->unkbe84++;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x10) {
            work->unkbe84 += 6;
            if (work->unkbe84 > work->unkbe98 - 1) {
                work->unkbe84 = work->unkbe98 - 1;
            }
            func_ov000_021b6b54(bar);
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x20) {
            if (work->unkbe84 >= 6) {
                work->unkbe84 -= 6;
            } else {
                work->unkbe84 = 0;
            }
            func_ov000_021b6b34(bar);
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        index = work->unkbe84;
        if (index < func_ov000_021b6bc8(&work->unk188)) {
            func_ov000_021b6bc0(&work->unk188, index);
        }
        index = work->unkbe84;
        if (index >= func_ov000_021b6bc8(&work->unk188) + 6) {
            func_ov000_021b6bc0(&work->unk188, index - 5);
        }
    } else {
        if (work->unk0 != 0 && work->unk0 != 2) {
            return;
        }
        if (data_02094c60.unk44 & 0x700) {
            work->unka36c = (work->unka36c & 1) + 1;
            work->unka368 = 1;
            work->unkbe84 = 0;
            Sound_PlayEffect(0x35, -1, 0, 1);
        }
    }
}
