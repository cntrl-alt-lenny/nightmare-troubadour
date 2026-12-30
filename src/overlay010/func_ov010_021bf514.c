typedef struct Script Script;

typedef struct {
    Script *script;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    char *unk1c;
    char pad20[0x50];
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
} Unk021bf514;

extern char data_ov003_021bb224[];
extern char data_0208f900[];

extern int Script_GetSharedValue(int index);
extern int Script_Start(Script *script);
extern int func_0201efbc(void *ptr);
extern Script *func_0201f130(void *entry);
extern int func_0201eda0(void);
extern int func_ov010_021bf204(Unk021bf514 *self, int show);
extern int func_ov010_021bf334(Unk021bf514 *self, int value);
extern char *func_ov010_021bf368(Unk021bf514 *self);
extern int func_ov010_021bf370(Unk021bf514 *self, int value);
extern int func_ov003_021b7a04(void *self, int value);
extern int func_ov003_021b7a10(void *self, int show);
extern int func_ov003_021b7a7c(void *self, int arg1);
extern int func_ov003_021b7af0(void *self, int value);
extern int func_ov003_021b7b0c(void *self, int card);
extern int func_ov003_021b7c5c(void *self);
extern int func_ov003_021b7e18(void *self);
extern int func_ov003_021b7e5c(void *self, int value);

int func_ov010_021bf514(Unk021bf514 *self) {
    void *window = data_ov003_021bb224;

    switch (self->unk4) {
    case 0:
        if (self->unk8 == 6) {
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        if (self->script != 0) {
            if ((Script_GetSharedValue(0) & 4) == 0) {
                func_0201efbc(self->script);
                self->script = 0;
                func_ov010_021bf204(self, 0);
            } else {
                if (self->unkC == 10) {
                    func_ov010_021bf204(self, 1);
                }
                self->unk14 += 2;
                if (self->unk14 > 0x1f) {
                    self->unk14 = 0x1f;
                }
                func_ov010_021bf334(self, self->unk14);
            }
        } else if (Script_GetSharedValue(0) & 4) {
            self->script = func_0201f130(data_0208f900);
            Script_Start(self->script);
            self->unk80 = 0;
            func_ov010_021bf334(self, 0);
            func_ov010_021bf370(self, (int)func_ov010_021bf368(self));
            func_ov010_021bf204(self, 0);
            self->unk14 = 0;
            self->unkC = 0;
        }
        if (self->unk10 != 0) {
            if ((Script_GetSharedValue(0) & 8) == 0) {
                func_ov003_021b7a10(window, 0);
                func_ov003_021b7a7c(window, 0);
                func_ov003_021b7e18(window);
                self->unk10 = 0;
            } else {
                if (self->unkC == 10) {
                    func_ov003_021b7a10(window, 1);
                    func_ov003_021b7a7c(window, 1);
                }
                if (self->unk14 < 0x1f) {
                    self->unk14 += 2;
                    if (self->unk14 > 0x1f) {
                        self->unk14 = 0x1f;
                    }
                    func_ov003_021b7af0(window, self->unk14);
                }
                func_ov003_021b7a04(window, self->unk7c);
                func_ov003_021b7b0c(window, self->unk18);
                func_ov003_021b7c5c(window);
            }
        } else if (func_0201eda0() > 0 && (Script_GetSharedValue(0) & 8)) {
            func_ov003_021b7e5c(window, 4);
            func_ov003_021b7af0(window, 0);
            func_ov003_021b7a10(window, 0);
            func_ov003_021b7a7c(window, 0);
            func_ov003_021b7a04(window, self->unk7c);
            func_ov003_021b7b0c(window, self->unk18);
            func_ov003_021b7c5c(window);
            self->unk10 = 1;
            self->unk14 = 0;
            self->unkC = 0;
        }
        self->unkC++;
        break;
    case 2:
        return 0;
    }
    self->unk8++;
    return 1;
}
