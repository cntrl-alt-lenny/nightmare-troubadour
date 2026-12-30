#include "../game/ov020_shared.h"

extern u32 Card_GetAttribute(int id);

int func_ov020_0221fd50(int id, int idx) {
    if (id == data_ov020_0227ba24[idx].unk0_13) {
        return 1;
    }
    switch (id) {
    case 0x1698:
        return Card_GetAttribute(data_ov020_0227ba24[idx].unk0_0) == 2;
    case 0x1716:
        if (data_ov020_0227ba24[idx].unk0_0 == 0x18c7) {
            return 1;
        }
        return Card_GetAttribute(data_ov020_0227ba24[idx].unk0_0) == 5;
    }
    return 0;
}
