#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern int func_ov000_021c1d80(int arg0, int arg1);

void func_0201327c(void) {
    Main_02019a88 *work = func_02019880();
    Main_020192dc *event = &work->unk3c0;

    switch (work->unk482) {
    case '4':
        event->unk0 = func_ov000_021c1d80(1, 1);
        return;
    case '3':
        event->unk0 = func_ov000_021c1d80(1, 3);
        return;
    case '2':
        if (work->unk494_18) {
            event->unk0 = func_ov000_021c1d80(1, 6);
        } else {
            event->unk0 = func_ov000_021c1d80(1, 2);
        }
        return;
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
    case ':':
        event->unk0 = func_ov000_021c1d80(1, 6);
        return;
    case '1':
        event->unk0 = func_ov000_021c1d80(1, 6);
        return;
    }
}
