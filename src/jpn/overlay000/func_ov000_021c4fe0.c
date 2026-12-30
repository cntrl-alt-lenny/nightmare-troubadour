#include "../game/ov000_shared.h"
#include "../game/save.h"

extern const char data_ov000_02254924[];
extern const char data_ov000_02254888[];

extern char *GameText_Get(int id);

const char *func_ov000_021c4fe0(int page) {
    Ov000_0225dcc4 *keyboard = &data_ov000_02272b04;

    if (gSave.language == 0) {
        switch (page) {
        case 0:
            if (keyboard->unk40 == 1 || keyboard->unk40 == 2) {
                return data_ov000_02254924;
            }
            return data_ov000_02254888;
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
