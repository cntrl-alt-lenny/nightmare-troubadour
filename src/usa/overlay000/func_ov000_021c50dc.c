#include "../game/ov000_shared.h"
#include "../game/save.h"

extern const char data_ov000_02254a20[];
extern const char data_ov000_02254984[];

extern char *GameText_Get(int id);

const char *func_ov000_021c50dc(int page) {
    Ov000_0225dcc4 *keyboard = &data_ov000_02274ce4;

    if (gSave.language == 0) {
        switch (page) {
        case 0:
            if (keyboard->unk40 == 1 || keyboard->unk40 == 2) {
                return data_ov000_02254a20;
            }
            return data_ov000_02254984;
        case 1:
            return GameText_Get(0xf7);
        case 2:
            return GameText_Get(0xf9);
        case 3:
            return &keyboard->unkc8[0x16];
        }
    } else {
        return GameText_Get(page + 0xf7);
    }
    return 0;
}
