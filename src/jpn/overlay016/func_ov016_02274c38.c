#include "../game/ov016_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

extern Main_020192dc *func_020190d4(void);
extern void func_ov016_0227529c(int index);
extern int func_ov000_021c1db8(int row, int column);
extern void func_ov000_021c1c6c(int arg0);
extern int func_ov016_02275194(void);
extern void func_02013fc4(void);
extern void func_020187c0(int id);
extern int func_ov016_022750ec(void);
extern void func_02013254(int id);
extern Main_020192dc *func_02012f24(void);
extern int func_ov000_021c1d80(int arg0, int arg1);

void func_ov016_02274c38(void) {
    Ov016Work *work = &data_ov016_0227dec0;

    switch (work->unk890_24) {
    case 0:
        switch (work->unk890) {
        case 0:
            work->unk895 = 5;
            return;
        case 1:
            switch (work->unk896) {
            case 0: {
                Main_020192dc *entry = func_020190d4();

                func_ov016_0227529c(work->unk890);
                entry->unk0 = func_ov000_021c1db8(0, 0x79);
                if (entry->unk0 != 0) {
                    func_ov000_021c1c6c(entry->unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02275194() == 0) {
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
                Main_020192dc *entry = func_020190d4();

                func_ov016_0227529c(work->unk890);
                entry->unk0 = func_ov000_021c1db8(0, 0x76);
                if (entry->unk0 != 0) {
                    func_ov000_021c1c6c(entry->unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02275194() == 0) {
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

                func_02013fc4();
                switch (work->unk890) {
                case 3:
                    func_020187c0(0x19);
                    break;
                case 5:
                    func_020187c0(0x11);
                    break;
                case 4:
                    func_020187c0(0x12);
                    break;
                }
                func_02013254(func_ov016_022750ec());
                unk0 = func_02012f24()->unk0;
                if (unk0 != 0) {
                    func_ov000_021c1c6c(unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02275194() != 0) {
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
                Main_020192dc *entry = func_020190d4();

                func_ov016_0227529c(0);
                entry->unk0 = func_ov000_021c1db8(0, 0x7a);
                if (entry->unk0 != 0) {
                    func_ov000_021c1c6c(entry->unk0);
                }
                work->unk896++;
                work->unk895--;
                return;
            }
            case 1:
                if (func_ov016_02275194() == 0) {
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

            func_02013fc4();
            switch (work->unk890) {
            case 1:
                switch (work->unk890_16) {
                case 1:
                    gSharedState.result = 0x33;
                    work->unk895 = 11;
                    skip = 1;
                    break;
                case 2:
                    func_ov000_021c1c6c(func_ov000_021c1d80(1, 5));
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
                    func_020187c0(0x13);
                    break;
                case 2:
                    func_020187c0(0x14);
                    break;
                }
                break;
            }
            func_02013254(func_ov016_022750ec());
            if (skip == 0) {
                unk0 = func_02012f24()->unk0;
                if (unk0 != 0) {
                    func_ov000_021c1c6c(unk0);
                }
            }
            work->unk896++;
            work->unk895--;
            return;
        }
        case 1:
            func_ov016_02275194();
            return;
        }
        return;
    }
}
