typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Unk021bdb74;

extern char data_ov003_021bb224[];

extern int func_ov003_021b7a10(void *self, int show);
extern void func_ov003_021b7a7c(void *self, int arg1);
extern int func_ov003_021b7af0(void *self, int value);
extern void func_ov003_021b7b0c(void *self, int value);
extern int func_ov003_021b7c5c(void *self);
extern void func_ov003_021b7e5c(void *self, int value);
extern int func_0201eda0(void);
extern int Script_GetSharedValue(int index);

int func_ov004_021bdb74(Unk021bdb74 *self) {
    void *window = data_ov003_021bb224;

    if (self->unk4 != 0) {
        if (self->unk0 == 0x3c) {
            func_ov003_021b7a10(window, 1);
            func_ov003_021b7a7c(window, 1);
        }
        self->unk8 += 2;
        if (self->unk8 > 0x1f) {
            self->unk8 = 0x1f;
        }
        func_ov003_021b7af0(window, self->unk8);
        func_ov003_021b7b0c(window, self->unkC);
        func_ov003_021b7c5c(window);
    } else {
        if (func_0201eda0() > 0 && (Script_GetSharedValue(0) & 0x80)) {
            func_ov003_021b7e5c(window, 2);
            func_ov003_021b7af0(window, 0);
            func_ov003_021b7a10(window, 0);
            func_ov003_021b7a7c(window, 0);
            func_ov003_021b7b0c(window, self->unkC);
            func_ov003_021b7c5c(window);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        self->unk0 = 0;
    }
    self->unk0++;
    return 1;
}
