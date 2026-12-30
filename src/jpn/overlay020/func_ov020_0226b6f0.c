#include "../game/ov020_status.h"
#include "../game/main_shared.h"
#include "../game/ov020_duel_info.h"

extern void func_ov020_0226bfd4(Ov020DuelStatus *status, int player, int face);
extern int func_ov020_021c7a0c(int player);
extern u32 Touch_IsHeld(void);
extern void func_ov020_0226bc80(Ov020DuelStatus *status, int player, int face);
extern void func_ov020_0226bea8(Ov020DuelStatus *status, int player);

void func_ov020_0226b6f0(Ov020DuelStatus *self) {
    int i;

    if (self->enabled == 0) {
        return;
    }
    if (self->visible != 0 && self->slide < 4) {
        self->slide++;
    } else if (self->visible == 0 && self->slide > 0) {
        self->slide--;
    }
    self->unk14++;
    if (self->visible != 0) {
        for (i = 0; i < 2; i++) {
            if (self->faceTicks[i] > 0) {
                if (--self->faceTicks[i] == 0) {
                    func_ov020_0226bfd4(self, i, 0);
                }
            }
        }
    }
    if (func_ov020_021c7a0c(gOv020_DuelInfo.localPlayer) == 0) {
        self->unk5c = 0;
    } else if (Touch_IsHeld() != 0 || data_02093340.unk42 != 0) {
        self->unk5c = 1;
    }
    if (self->unk54 != 0) {
        self->unk54--;
        return;
    }
    if (self->changeTimer > 0x80) {
        self->changeTimer -= 4;
        if (self->changeTimer == 0x80) {
            self->unk54 = 0x20;
        }
    } else if (self->changeTimer == 0x80 && (self->remaining[0] != 0 || self->remaining[1] != 0)) {
        for (i = 0; i < 2; i++) {
            int delta = self->remaining[i];
            if (delta != 0) {
                int amount = delta >= 0 ? delta : -delta;
                if (amount >= 0x32) {
                    amount = 0x32;
                }
                if (delta > 0) {
                    if (self->changeMode != 0 || self->lifePoints[i] != 0) {
                        self->lifePoints[i] += amount;
                    }
                    self->remaining[i] -= amount;
                } else {
                    int value = self->lifePoints[i] - amount;
                    if (value <= 0) {
                        self->lifePoints[i] = 0;
                        self->remaining[i] = 0;
                    } else {
                        self->lifePoints[i] = value < 0 ? 0 : value;
                        self->remaining[i] += amount;
                    }
                }
            }
        }
    } else if (self->changeTimer != 0) {
        if (self->changeMode == 5) {
            self->changeTimer = 0;
        } else {
            self->changeTimer -= 8;
        }
        if (self->changeTimer == 0) {
            self->change[1] = 0;
            self->change[0] = self->change[1];
        }
    }
    if (self->changeTimer != 0) {
        switch (self->changeMode) {
        case 0:
            for (i = 0; i < 2; i++) {
                if (self->remaining[i] != 0) {
                    func_ov020_0226bc80(self, i, 1);
                }
            }
            break;
        case 1:
        case 2:
            for (i = 0; i < 2; i++) {
                if (self->remaining[i] != 0) {
                    func_ov020_0226bc80(self, i, 2);
                }
            }
            break;
        }
    }
    if (self->playerScale != 0) {
        if (self->playerScale == 0x80) {
            func_ov020_0226bea8(self, self->turnPlayer);
        }
        self->playerScale -= 4;
    }
}
