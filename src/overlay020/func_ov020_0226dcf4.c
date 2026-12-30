typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int turnPlayer;
    int phase;
    int unk14;
    int playerScale;
    int unk1c[2];
    char pad24[0x10];
    int unk34[2];
    int unk3c[2];
    int unk44[2];
    int changeTimer;
    int unk50;
    int unk54;
    char pad58[4];
    int unk5c;
    int resultBanner;
} Ov020DuelStatus;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    char pad0[0x42];
    u16 unk42;
} Unk02094c60;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk02094c60 data_02094c60;
extern void func_ov020_0226e5d8(Ov020DuelStatus *status, int player, int face);
extern int func_ov020_021c9c0c(int player);
extern u32 Touch_IsHeld(void);
extern void func_ov020_0226e284(Ov020DuelStatus *status, int player, int face);
extern void func_ov020_0226e4ac(Ov020DuelStatus *status, int player);

void func_ov020_0226dcf4(Ov020DuelStatus *self) {
    int i;

    if (self->unk0 == 0) {
        return;
    }
    if (self->unk4 != 0 && self->unk8 < 4) {
        self->unk8++;
    } else if (self->unk4 == 0 && self->unk8 > 0) {
        self->unk8--;
    }
    self->unk14++;
    if (self->unk4 != 0) {
        for (i = 0; i < 2; i++) {
            if (self->unk34[i] > 0) {
                if (--self->unk34[i] == 0) {
                    func_ov020_0226e5d8(self, i, 0);
                }
            }
        }
    }
    if (func_ov020_021c9c0c(gOv020_DuelInfo.unk4) == 0) {
        self->unk5c = 0;
    } else if (Touch_IsHeld() != 0 || data_02094c60.unk42 != 0) {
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
    } else if (self->changeTimer == 0x80 && (self->unk3c[0] != 0 || self->unk3c[1] != 0)) {
        for (i = 0; i < 2; i++) {
            int delta = self->unk3c[i];
            if (delta != 0) {
                int amount = delta >= 0 ? delta : -delta;
                if (amount >= 0x32) {
                    amount = 0x32;
                }
                if (delta > 0) {
                    if (self->unk50 != 0 || self->unk1c[i] != 0) {
                        self->unk1c[i] += amount;
                    }
                    self->unk3c[i] -= amount;
                } else {
                    int value = self->unk1c[i] - amount;
                    if (value <= 0) {
                        self->unk1c[i] = 0;
                        self->unk3c[i] = 0;
                    } else {
                        self->unk1c[i] = value < 0 ? 0 : value;
                        self->unk3c[i] += amount;
                    }
                }
            }
        }
    } else if (self->changeTimer != 0) {
        if (self->unk50 == 5) {
            self->changeTimer = 0;
        } else {
            self->changeTimer -= 8;
        }
        if (self->changeTimer == 0) {
            self->unk44[1] = 0;
            self->unk44[0] = self->unk44[1];
        }
    }
    if (self->changeTimer != 0) {
        switch (self->unk50) {
        case 0:
            for (i = 0; i < 2; i++) {
                if (self->unk3c[i] != 0) {
                    func_ov020_0226e284(self, i, 1);
                }
            }
            break;
        case 1:
        case 2:
            for (i = 0; i < 2; i++) {
                if (self->unk3c[i] != 0) {
                    func_ov020_0226e284(self, i, 2);
                }
            }
            break;
        }
    }
    if (self->playerScale != 0) {
        if (self->playerScale == 0x80) {
            func_ov020_0226e4ac(self, self->turnPlayer);
        }
        self->playerScale -= 4;
    }
}
