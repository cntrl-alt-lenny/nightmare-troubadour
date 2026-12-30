#include "game/ov000_shared.h"
#include "game/ov001_shared.h"

typedef struct {
    char pad0[0xe8c];
    int unke8c;
} UnkOv001Sub;

extern Ov001_022631e8 data_ov001_022631e8;
extern UnkOv001Sub data_ov001_0226e1e8;
extern Ov000_02279324 data_ov001_02263370;
extern int func_ov001_02260828(int allowHeld);
extern int func_ov000_021b6bc8(void *);
extern void func_ov001_02261a74(int flags);
extern void func_ov001_02261968(int flags, int first, int selected, int arg3);
extern void func_ov001_02261b90(void);
extern void func_ov001_02262070(void);

void func_ov001_0226179c(int force) {
    Ov001_022631e8 *work = &data_ov001_022631e8;
    int row = func_ov001_02260828(0);
    int first = func_ov000_021b6bc8(&data_ov001_02263370);
    int scrolled = 0;
    int moved = 0;

    if (data_ov001_0226e1e8.unke8c != first) {
        work->unkbe8c = first;
        scrolled = 1;
    }
    if (row != 0) {
        work->unkbe90 = (u8)row;
        work->unkbe84 = work->unkbe90 - 1 + first;
        if (work->unkbe88 != work->unkbe84) {
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        work->unkbe88 = work->unkbe84;
    }
    if (work->unkbe88 != work->unkbe84) {
        work->unkbe88 = work->unkbe84;
        work->unkbe9c = 0;
        moved = 1;
    }
    if (work->unkbe84 < first || work->unkbe84 > first + (work->unkbe98 >= 6 ? 6 : work->unkbe98) - 1) {
        work->unkbe90 = 0;
    } else {
        work->unkbe90 = (u8)(work->unkbe84 - first + 1);
    }
    if (scrolled || force) {
        func_ov001_02261a74(0xc);
        func_ov001_02261968(0xc, first, work->unkbe84, 0);
    }
    if ((row == work->unkbe94 || work->unkbe90 == 0 || row == 0) && !force && !moved) {
        return;
    }
    work->unkbe9c = 0;
    work->unkbe94 = (u8)row;
    func_ov001_02261a74(3);
    func_ov001_02261968(3, first, work->unkbe84, 0);
    func_ov001_02261b90();
    func_ov001_02262070();
}
