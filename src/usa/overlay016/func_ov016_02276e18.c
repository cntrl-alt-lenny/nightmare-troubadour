#include "../game/ov016_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

extern Main_020192dc *func_0201911c(void);
extern void func_ov016_0227747c(int index);
extern int func_ov000_021c1eb4(int row, int column);
extern void func_ov000_021c1d68(int arg0);
extern int func_ov016_02277374(void);
extern void func_0201400c(void);
extern void func_02018808(int id);
extern int func_ov016_022772cc(void);
extern void func_0201329c(int id);
extern Main_020192dc *func_02012f6c(void);
extern int func_ov000_021c1e7c(int arg0, int arg1);

void func_ov016_02276e18(void) {
    Ov016Work *work = &data_ov016_022800a0;

    switch (work->unk890_24) {
    case 0:
        switch (work->unk890) {
        case 0:
            work->unk895 = 5;
            return;
        case 1:
            switch (work->unk896) {
            case 0: {
                Main_020192dc *entry = func_0201911c();

                func_ov016_0227747c(work->unk890);
                entry->unk0 = func_ov000_021c1eb4(0, 0x79);
                if (entry->unk0 != 0) {
                    func_ov000_021c1d68(entry->unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02277374() == 0) {
                    return;
                }
                work->unk890_24 = 1;
                work->unk890_8 = -1;
                return;
            }
            return;
        case 2:
            switch (work->unk896) {
            case 0: {
                Main_020192dc *entry = func_0201911c();

                func_ov016_0227747c(work->unk890);
                entry->unk0 = func_ov000_021c1eb4(0, 0x76);
                if (entry->unk0 != 0) {
                    func_ov000_021c1d68(entry->unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02277374() == 0) {
                    return;
                }
                work->unk890_24 = 1;
                work->unk890_8 = -1;
                return;
            }
            return;
        default:
            switch (work->unk896) {
            case 0: {
                int unk0;

                func_0201400c();
                switch (work->unk890) {
                case 3:
                    func_02018808(0x19);
                    break;
                case 5:
                    func_02018808(0x11);
                    break;
                case 4:
                    func_02018808(0x12);
                    break;
                }
                func_0201329c(func_ov016_022772cc());
                unk0 = func_02012f6c()->unk0;
                if (unk0 != 0) {
                    func_ov000_021c1d68(unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02277374() != 0) {
                    work->unk890_8 = -1;
                }
                return;
            }
            return;
        }
    case 1:
        if (work->unk890_16 == 0) {
            switch (work->unk896) {
            case 0: {
                Main_020192dc *entry = func_0201911c();

                func_ov016_0227747c(0);
                entry->unk0 = func_ov000_021c1eb4(0, 0x7a);
                if (entry->unk0 != 0) {
                    func_ov000_021c1d68(entry->unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02277374() == 0) {
                    return;
                }
                work->unk890_24 = 0;
                work->unk890_8 = -1;
                work->unk895 = 12;
                return;
            }
            return;
        }
        if (work->unk890 != 1 && work->unk890 != 2) {
            return;
        }
        switch (work->unk896) {
        case 0: {
            int unk0;
            int skip = 0;

            func_0201400c();
            switch (work->unk890) {
            case 1:
                switch (work->unk890_16) {
                case 1:
                    gSharedState.result = 0x33;
                    work->unk895 = 11;
                    skip = 1;
                    break;
                case 2:
                    func_ov000_021c1d68(func_ov000_021c1e7c(1, 5));
                    work->unk898_28 = 1;
                    skip = 1;
                    break;
                case 3:
                    gSharedState.result = 0x35;
                    work->unk895 = 11;
                    skip = 1;
                    break;
                }
                break;
            case 2:
                switch (work->unk890_16) {
                case 1:
                    func_02018808(0x13);
                    break;
                case 2:
                    func_02018808(0x14);
                    break;
                }
                break;
            }
            func_0201329c(func_ov016_022772cc());
            if (skip == 0) {
                unk0 = func_02012f6c()->unk0;
                if (unk0 != 0) {
                    func_ov000_021c1d68(unk0);
                }
            }
            work->unk896++;
            work->unk895--;
            return;
        }
        case 1:
            func_ov016_02277374();
            return;
        }
        return;
    }
}
