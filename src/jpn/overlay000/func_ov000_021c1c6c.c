#include "../game/ov000_shared.h"
#include "../game/shared_scene.h"

extern void func_ov000_021c1d24(int arg0);
extern void func_ov000_021bcc78(int *variant, int *picture, int *partOfDay, int *effect);

void func_ov000_021c1c6c(int arg0) {
    int variant;
    int picture;
    int partOfDay;
    int effect;

    func_ov000_021c1d24(arg0);
    data_ov000_02272024.unk30 = 0;
    data_ov000_02272024.unk2c = 0;
    data_ov000_02272024.brightTo = 0;
    data_ov000_02272024.blendTo = 0x10;
    func_ov000_021bcc78(&variant, &picture, &partOfDay, &effect);
    data_ov000_02272024.unk34_0 = variant;
    data_ov000_02272024.unk34_8 = picture;
    data_ov000_02272024.unk34_13 = partOfDay;
    data_ov000_02272024.unk34_18 = effect;
    data_ov000_02272024.unk38 = gSharedState.music;
}
