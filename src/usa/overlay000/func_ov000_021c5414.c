#include <nitro/os_format.h>
#include "../game/ov000_shared.h"
#include "../game/library_objects.h"

extern const char data_ov000_022716a4[];

extern void func_02034ffc(G3dRenderObj *obj, G3dAnmObj *arg);

void func_ov000_021c5414(Ov000_021c798c *arg0, const char *name) {
    int zero;
    char text[0x20];
    Ov000_021b8e24 params;

    func_02034ffc(&arg0->unk1c, arg0->unkC[0]->unk0);
    zero = 0;
    OS_SPrintf(text, data_ov000_022716a4, name);
    func_ov000_021b7bbc(&params);
    params.unk0 = text;
    params.unk4 = arg0->unk4;
    params.unk8 = &arg0->unk18;
    params.unkC = &arg0->unkC[1];
    params.unk10 = &arg0->unk1c;
    params.unk18 = &zero;
    func_ov000_021b6d78(&params);
}
