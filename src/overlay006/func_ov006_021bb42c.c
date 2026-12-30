#include "game/ov006_shared.h"
#include "game/shared_scene.h"

extern Ov006_021bb7dc data_ov006_021c0370;
extern Ov006_021c03f4 data_ov006_021c03f4;
extern u32 data_02097c34[];

extern void func_02011fa4(int id, int value);
extern int func_ov006_021be6b8(Ov006_021bb7dc *self);
extern int func_ov006_021beffc(Ov006_021c03f4 *self);
extern int func_0201f2cc(void);
extern void func_02026db4(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov006_021bb42c(void) {
    if (data_ov006_021c0370.unk18 == 1) {
        int id = data_ov006_021c0370.unk1C;
        int value = data_ov006_021c0370.unk20;

        func_02011fa4(id, (data_02097c34[id / 32] & (1u << (id % 32))) ? 0 : value + 1);
        gSharedState.extraFrames = 1;
    } else {
        gSharedState.extraFrames = 0;
    }
    func_ov006_021be6b8(&data_ov006_021c0370);
    func_ov006_021beffc(&data_ov006_021c03f4);
    func_0201f2cc();
    func_02026db4();
    func_02026f24();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
