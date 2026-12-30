typedef unsigned int u32;
typedef short s16;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    char pad38[4];
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
} ScrollBar;

extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern u32 Touch_IsPressed(void);

int func_ov003_021b805c(ScrollBar *self) {
    int x, y;

    if (!Touch_IsHeld() && !func_02006590()) {
        return 1;
    }
    Touch_GetPoint(&x, &y);
    if (self->unk3C == 0) {
        if (Touch_IsPressed()) {
            int hit;

            if (self->unk0 == 0) {
                hit = x >= self->unk2C && x <= self->unk30 &&
                      y >= (self->unk0 == 0 ?
                               self->unk2E + (self->unk36 - self->unk2E) * self->unk4 / self->unk8 :
                               self->unk2C + (self->unk34 - self->unk2C) * self->unk4 / self->unk8) &&
                      y <= self->unk32 + (self->unk0 == 0 ?
                                             self->unk2E + (self->unk36 - self->unk2E) * self->unk4 / self->unk8 :
                                             self->unk2C + (self->unk34 - self->unk2C) * self->unk4 / self->unk8) - self->unk2E;
            } else {
                int inside, inRange;
                int top = self->unk2E;
                hit = 0;
                inside = 0;
                inRange = y >= top && y <= self->unk32;
                if (inRange &&
                      x >= (self->unk0 == 0 ?
                               top + (self->unk36 - top) * self->unk4 / self->unk8 :
                               self->unk2C + (self->unk34 - self->unk2C) * self->unk4 / self->unk8)) {
                    inside = 1;
                }
                if (inside && x <= self->unk30 + (self->unk0 == 0 ?
                                             top + (self->unk36 - top) * self->unk4 / self->unk8 :
                                             self->unk2C + (self->unk34 - self->unk2C) * self->unk4 / self->unk8) - self->unk2C) {
                    hit = 1;
                }
            }
            if (hit) {
                self->unk40 = 1;
                self->unk48 = x;
                self->unk4C = y;
                self->unk50 = self->unk10;
                self->unk54 = self->unk4;
                self->unk58 = self->unk4;
            } else if (x >= self->unk1C && x <= self->unk20 &&
                       y >= self->unk1E && y <= self->unk22) {
                self->unk40 = 2;
            } else if (x >= self->unk24 && x <= self->unk28 &&
                       y >= self->unk26 && y <= self->unk2A) {
                self->unk40 = 3;
            } else if (x >= self->unk14 && x <= self->unk18 &&
                       y >= self->unk16 && y <= self->unk1A) {
                int pos = (self->unk0 == 0 ?
                              self->unk2E + (self->unk36 - self->unk2E) * self->unk4 / self->unk8 :
                              self->unk2C + (self->unk34 - self->unk2C) * self->unk4 / self->unk8);
                self->unk40 = (self->unk0 == 0 ? y : x) < pos ? 4 : 5;
            } else {
                self->unk40 = 0;
            }
            if (self->unk40 != 0) {
                self->unk3C = 1;
                self->unk44 = 0;
            }
        }
    } else if (!Touch_IsHeld()) {
        self->unk40 = 0;
        self->unk3C = 0;
    }

    if (self->unk3C != 0) {
        switch (self->unk40) {
        case 1: {
            int delta = self->unk0 == 0 ? y - self->unk4C : x - self->unk48;
            int span = self->unk0 == 0 ? self->unk36 - self->unk2E : self->unk34 - self->unk2C;
            int start = (self->unk0 == 0 ?
                            self->unk2E + (self->unk36 - self->unk2E) * self->unk54 / self->unk8 :
                            self->unk2C + (self->unk34 - self->unk2C) * self->unk54 / self->unk8);
            int step, value;

            if (start + delta < (self->unk0 == 0 ? self->unk2E : self->unk2C)) {
                delta = (self->unk0 == 0 ? self->unk2E : self->unk2C) - start;
            }
            if (start + delta > (self->unk0 == 0 ?
                                    self->unk2E + (self->unk36 - self->unk2E) * self->unk8 / self->unk8 :
                                    self->unk2C + (self->unk34 - self->unk2C) * self->unk8 / self->unk8)) {
                delta = (self->unk0 == 0 ?
                            self->unk2E + (self->unk36 - self->unk2E) * self->unk8 / self->unk8 :
                            self->unk2C + (self->unk34 - self->unk2C) * self->unk8 / self->unk8) - start;
            }
            step = (self->unk0 == 0 ?
                       self->unk2E + (self->unk36 - self->unk2E) * 1 / self->unk8 :
                       self->unk2C + (self->unk34 - self->unk2C) * 1 / self->unk8) - (self->unk0 == 0 ? self->unk2E : self->unk2C);
            value = (self->unk0 == 0 ?
                     start + delta + step / 2 - self->unk2E :
                     start + delta + step / 2 - self->unk2C) * self->unk8 / span;
            if (value != self->unk58) {
                self->unk58 = value;
                self->unk4 = value;
                self->unk10 = self->unk50 - (value - self->unk54);
            }
            break;
        }
        case 2:
            if (x >= self->unk1C && x <= self->unk20 &&
                y >= self->unk1E && y <= self->unk22) {
                if (self->unk44 == 0 || self->unk44 == 20) {
                    if (self->unk4 > 0) {
                        self->unk4--;
                        self->unk10++;
                    }
                }
                self->unk44++;
                if (self->unk44 > 20) {
                    self->unk44 -= 3;
                }
            }
            break;
        case 3:
            if (x >= self->unk24 && x <= self->unk28 &&
                y >= self->unk26 && y <= self->unk2A) {
                if (self->unk44 == 0 || self->unk44 == 20) {
                    if (self->unk4 < self->unk8) {
                        self->unk4++;
                        self->unk10--;
                    }
                }
                self->unk44++;
                if (self->unk44 > 20) {
                    self->unk44 -= 3;
                }
            }
            break;
        case 4:
            if (x >= self->unk14 && x <= self->unk18 &&
                y >= self->unk16 && y <= self->unk1A) {
                if (self->unk0 == 0 ?
                    y < (self->unk0 == 0 ?
                            self->unk2E + (self->unk36 - self->unk2E) * self->unk4 / self->unk8 :
                            self->unk2C + (self->unk34 - self->unk2C) * self->unk4 / self->unk8) :
                    x < (self->unk0 == 0 ?
                            self->unk2E + (self->unk36 - self->unk2E) * self->unk4 / self->unk8 :
                            self->unk2C + (self->unk34 - self->unk2C) * self->unk4 / self->unk8)) {
                    if (self->unk44 == 0 || self->unk44 == 20) {
                        if (self->unk4 > 0) {
                            int old = self->unk4;
                            self->unk4 -= self->unkC;
                            if (self->unk4 < 0) {
                                self->unk4 = 0;
                            }
                            self->unk10 -= self->unk4 - old;
                        }
                    }
                    self->unk44++;
                    if (self->unk44 > 20) {
                        self->unk44 -= 3;
                    }
                }
            }
            break;
        case 5:
            if (x >= self->unk14 && x <= self->unk18 &&
                y >= self->unk16 && y <= self->unk1A) {
                if (self->unk0 == 0 ?
                    y > self->unk32 + (self->unk0 == 0 ?
                                          self->unk2E + (self->unk36 - self->unk2E) * self->unk4 / self->unk8 :
                                          self->unk2C + (self->unk34 - self->unk2C) * self->unk4 / self->unk8) - self->unk2E :
                    x > self->unk30 + (self->unk0 == 0 ?
                                          self->unk2E + (self->unk36 - self->unk2E) * self->unk4 / self->unk8 :
                                          self->unk2C + (self->unk34 - self->unk2C) * self->unk4 / self->unk8) - self->unk2C) {
                    if (self->unk44 == 0 || self->unk44 == 20) {
                        if (self->unk4 < self->unk8) {
                            int old = self->unk4;
                            self->unk4 += self->unkC;
                            if (self->unk4 >= self->unk8) {
                                self->unk4 = self->unk8;
                            }
                            self->unk10 -= self->unk4 - old;
                        }
                    }
                    self->unk44++;
                    if (self->unk44 > 20) {
                        self->unk44 -= 3;
                    }
                }
            }
            break;
        }
    }
    return 1;
}
