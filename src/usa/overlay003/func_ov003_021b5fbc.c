#include "../game/ov003_shared.h"

extern u32 Touch_IsHeld(void);
extern u32 func_020064b8(void);
extern void Touch_GetPoint(int *x, int *y);
extern u32 Touch_IsPressed(void);

int func_ov003_021b5fbc(Ov003ScrollBar *self) {
    int x, y;

    if (!Touch_IsHeld() && !func_020064b8()) {
        return 1;
    }
    Touch_GetPoint(&x, &y);
    if (self->unk3C == 0) {
        if (Touch_IsPressed()) {
            int hit;

            if (self->unk0 == 0) {
                hit = x >= self->unk14[3].unk0 && x <= self->unk14[3].unk4 &&
                      y >= (self->unk0 == 0 ?
                               self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * self->unk4 / self->unk8 :
                               self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk4 / self->unk8) &&
                      y <= self->unk14[3].unk6 + (self->unk0 == 0 ?
                                             self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * self->unk4 / self->unk8 :
                                             self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk4 / self->unk8) - self->unk14[3].unk2;
            } else {
                int inside, inRange;
                int top = self->unk14[3].unk2;
                hit = 0;
                inside = 0;
                inRange = y >= top && y <= self->unk14[3].unk6;
                if (inRange &&
                      x >= (self->unk0 == 0 ?
                               top + (self->unk14[4].unk2 - top) * self->unk4 / self->unk8 :
                               self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk4 / self->unk8)) {
                    inside = 1;
                }
                if (inside && x <= self->unk14[3].unk4 + (self->unk0 == 0 ?
                                             top + (self->unk14[4].unk2 - top) * self->unk4 / self->unk8 :
                                             self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk4 / self->unk8) - self->unk14[3].unk0) {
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
            } else if (x >= self->unk14[1].unk0 && x <= self->unk14[1].unk4 &&
                       y >= self->unk14[1].unk2 && y <= self->unk14[1].unk6) {
                self->unk40 = 2;
            } else if (x >= self->unk14[2].unk0 && x <= self->unk14[2].unk4 &&
                       y >= self->unk14[2].unk2 && y <= self->unk14[2].unk6) {
                self->unk40 = 3;
            } else if (x >= self->unk14[0].unk0 && x <= self->unk14[0].unk4 &&
                       y >= self->unk14[0].unk2 && y <= self->unk14[0].unk6) {
                int pos = (self->unk0 == 0 ?
                              self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * self->unk4 / self->unk8 :
                              self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk4 / self->unk8);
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
            int span = self->unk0 == 0 ? self->unk14[4].unk2 - self->unk14[3].unk2 : self->unk14[4].unk0 - self->unk14[3].unk0;
            int start = (self->unk0 == 0 ?
                            self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * self->unk54 / self->unk8 :
                            self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk54 / self->unk8);
            int step, value;

            if (start + delta < (self->unk0 == 0 ? self->unk14[3].unk2 : self->unk14[3].unk0)) {
                delta = (self->unk0 == 0 ? self->unk14[3].unk2 : self->unk14[3].unk0) - start;
            }
            if (start + delta > (self->unk0 == 0 ?
                                    self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * self->unk8 / self->unk8 :
                                    self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk8 / self->unk8)) {
                delta = (self->unk0 == 0 ?
                            self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * self->unk8 / self->unk8 :
                            self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk8 / self->unk8) - start;
            }
            step = (self->unk0 == 0 ?
                       self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * 1 / self->unk8 :
                       self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * 1 / self->unk8) - (self->unk0 == 0 ? self->unk14[3].unk2 : self->unk14[3].unk0);
            value = (self->unk0 == 0 ?
                     start + delta + step / 2 - self->unk14[3].unk2 :
                     start + delta + step / 2 - self->unk14[3].unk0) * self->unk8 / span;
            if (value != self->unk58) {
                self->unk58 = value;
                self->unk4 = value;
                self->unk10 = self->unk50 - (value - self->unk54);
            }
            break;
        }
        case 2:
            if (x >= self->unk14[1].unk0 && x <= self->unk14[1].unk4 &&
                y >= self->unk14[1].unk2 && y <= self->unk14[1].unk6) {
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
            if (x >= self->unk14[2].unk0 && x <= self->unk14[2].unk4 &&
                y >= self->unk14[2].unk2 && y <= self->unk14[2].unk6) {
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
            if (x >= self->unk14[0].unk0 && x <= self->unk14[0].unk4 &&
                y >= self->unk14[0].unk2 && y <= self->unk14[0].unk6) {
                if (self->unk0 == 0 ?
                    y < (self->unk0 == 0 ?
                            self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * self->unk4 / self->unk8 :
                            self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk4 / self->unk8) :
                    x < (self->unk0 == 0 ?
                            self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * self->unk4 / self->unk8 :
                            self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk4 / self->unk8)) {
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
            if (x >= self->unk14[0].unk0 && x <= self->unk14[0].unk4 &&
                y >= self->unk14[0].unk2 && y <= self->unk14[0].unk6) {
                if (self->unk0 == 0 ?
                    y > self->unk14[3].unk6 + (self->unk0 == 0 ?
                                          self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * self->unk4 / self->unk8 :
                                          self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk4 / self->unk8) - self->unk14[3].unk2 :
                    x > self->unk14[3].unk4 + (self->unk0 == 0 ?
                                          self->unk14[3].unk2 + (self->unk14[4].unk2 - self->unk14[3].unk2) * self->unk4 / self->unk8 :
                                          self->unk14[3].unk0 + (self->unk14[4].unk0 - self->unk14[3].unk0) * self->unk4 / self->unk8) - self->unk14[3].unk0) {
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
