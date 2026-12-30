#include "game/main_shared.h"
#include "game/ov004_shared.h"
#include "game/shared_scene.h"

typedef struct {
    void *unk0;
    char pad4[8];
    int unkC;
    int unk10;
} Struct_021bed30;

extern Struct_021bed30 data_ov004_021bed30;
extern Ov004_021bdaa8 data_ov004_021beda4;
extern Ov004_021bedd4 data_ov004_021bedd4;
extern Main_02096fa8 data_02096fa8;

extern void func_020274b4(int id, int count);
extern void func_02027538(int id, int count);
extern int func_ov004_021bd154(void **handle);
extern int func_ov004_021bdaa8(Ov004_021bdaa8 *self);
extern int func_ov004_021bdc8c(Ov004_021bedd4 *self);
extern int func_0201f2cc(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov004_021bb490(void) {
    Struct_021bed30 *work = &data_ov004_021bed30;
    int state = work->unkC;

    if (state == 1) {
        int id = work->unk10;
        int rest;

        func_020274b4(id, 1);
        func_02027538(id, 1);
        rest = data_02096fa8.unk5fc - 1000;
        if (rest < 0) {
            rest = 0;
        }
        data_02096fa8.unk5fc = rest;
        gSharedState.extraFrames = 0;
    } else if (state == 3) {
        gSharedState.extraFrames = 1;
    } else {
        gSharedState.extraFrames = 0;
    }
    func_ov004_021bd154((void **)&data_ov004_021bed30);
    func_ov004_021bdaa8(&data_ov004_021beda4);
    func_ov004_021bdc8c(&data_ov004_021bedd4);
    func_0201f2cc();
    func_02026f24();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
