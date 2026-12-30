#include "../game/main_shared.h"
#include "../game/ov007_shared.h"
#include "../game/scene2d.h"

typedef struct Script Script;

extern int data_ov007_021b6688[];
extern int Script_GetSharedValue(int index);
extern int func_0202010c(int index, int value);
extern u32 func_02006488(void);

int func_ov007_021b47dc(Ov007_021b8e90 *holder) {
    int flags = Script_GetSharedValue(0);

    holder->unk28++;
    if (flags & 1) {
        holder->unk2C++;
    }
    if (holder->unk28 >= 0x69 && holder->unk2C < 0xe0) {
        if (++holder->unk20 >= 2) {
            holder->unk20 = 0;
            if (--holder->unk1C < 0) {
                holder->unk1C = 0xff;
            }
            if (++holder->unk24 >= 0x10) {
                holder->unk24 = 0;
                if (holder->unk14 < holder->unk10) {
                    func_ov007_021b45b0(holder, holder->unk18, holder->unk14);
                } else {
                    func_ov007_021b45b0(holder, holder->unk18, -1);
                    flags |= 1;
                }
                if (++holder->unk18 >= 0x10) {
                    holder->unk18 = 0;
                }
                holder->unk14++;
            }
        }
    }
    REG_DB_BG3OFS = ((-holder->unk1C << 16) & 0x1ff0000) | 0x1f8;

    if (holder->unk28 >= 0x186) {
        int time = holder->unk28 - 0x186;
        int picture = time / 540;
        int pictureTime = time % 540;

        flags &= ~6;
        if (picture >= 0 && picture < 10) {
            if (pictureTime == 0) {
                func_0202010c(2, data_ov007_021b6688[picture]);
                flags |= 2;
            } else if (pictureTime == 0x1c2) {
                flags |= 4;
            }
        }
    }
    {
        u16 pressed = data_02093340.unk44;

        if (holder->unk2C >= 0x2df) {
            if ((pressed & 9) || func_02006488()) {
                flags |= 8;
            }
        }
    }
    func_0202010c(0, flags);
    return 1;
}
