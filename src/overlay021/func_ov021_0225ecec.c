#include "game/ov021_shared.h"

typedef struct {
    u16 type;
    u16 value;
    char pad4[0x1c];
} Message;

struct SoundEntry;

extern BOOL Wireless_HasActivity(void);
extern BOOL Wireless_IsConnected(void);
extern BOOL func_02019c5c(void);
extern int func_0201a42c(int sender, u16 *dst);

int func_ov021_0225ecec(void) {
    Ov021SceneState *work;
    Message msg;

    if (!Wireless_HasActivity()) {
        return 1;
    }
    if (func_02019c5c()) {
        return 0;
    }
    if (!Wireless_IsConnected()) {
        return 0;
    }
    work = &data_ov021_022622e0;
    if (!func_0201a42c(4, &msg.type)) {
        return 1;
    }
    switch (msg.type) {
    case 0:
        work->unk5c = 1;
        work->unk4c[1] = msg.value;
        break;
    case 1:
        work->unk54 = msg.value ^ 1;
        Sound_PlayEffect(0x38, -1, 0, 3);
        break;
    case 2:
        work->unk60 = 1;
        work->unk54 = msg.value ^ 1;
        break;
    case 3:
        work->unk64 = 1;
        break;
    }
    return 1;
}
