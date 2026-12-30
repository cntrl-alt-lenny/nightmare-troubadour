#include "game/ov000_shared.h"
#include "game/shared_scene.h"

extern Ov000State data_ov000_0225d1d4;

extern void func_ov000_021c3f34(int arg0);
extern void func_ov000_021bee20(int *variant, int *picture, int *partOfDay, int *effect);

void func_ov000_021c3e7c(int arg0) {
    int variant;
    int picture;
    int partOfDay;
    int effect;

    func_ov000_021c3f34(arg0);
    data_ov000_0225d1d4.unk30 = 0;
    data_ov000_0225d1d4.unk2c = 0;
    data_ov000_0225d1d4.unk18_19 = 0;
    data_ov000_0225d1d4.unk1d = 0x10;
    func_ov000_021bee20(&variant, &picture, &partOfDay, &effect);
    data_ov000_0225d1d4.unk34_0 = variant;
    data_ov000_0225d1d4.unk34_8 = picture;
    data_ov000_0225d1d4.unk34_13 = partOfDay;
    data_ov000_0225d1d4.unk34_18 = effect;
    data_ov000_0225d1d4.unk38 = gSharedState.mode;
}
