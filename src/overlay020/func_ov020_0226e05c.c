typedef struct Struct_02094160 {
    char pad0[0xb70];
    int unkb70;
    char padb74[0x10];
    int unkb84;
} Struct_02094160;

typedef struct Ov020StatusPanel {
    int unk0;
    char pad4[0x5c];
    int unk60;
} Ov020StatusPanel;

extern Struct_02094160 gSharedState;
extern void func_ov020_0226e2c0(void *unused, int kind, int number);

static inline int IsModeOne(void) {
    return gSharedState.unkb70 == 1 ? 1u : 0u;
}

void func_ov020_0226e05c(Ov020StatusPanel *self) {
    if (self->unk0 == 0) {
        return;
    }
    if ((IsModeOne() && gSharedState.unkb84 != 0) || gSharedState.unkb70 == 3) {
        self->unk60 = 1;
        func_ov020_0226e2c0(self, gSharedState.unkb84, 0);
    }
}
