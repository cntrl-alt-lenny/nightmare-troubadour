typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
} Dialog;

typedef struct {
    char pad0[0xac];
    int unkac;
} Unk_02282ac8;

typedef struct {
    char pad0[0x42];
    u16 unk42;
} Unk02094c60;

extern Unk_02282ac8 data_ov020_02282ac8;
extern Unk02094c60 data_02094c60;

extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern int func_ov020_0225ead0(Dialog *dialog, int arg1);
extern int func_ov020_0225ec08(Dialog *dialog);

static inline int IsActive(void) {
    return data_ov020_02282ac8.unkac > 0;
}

int func_ov020_0225ec2c(Dialog *dialog) {
    if (!dialog->unk0) {
        return 0;
    }
    switch (IsActive()) {
    case 0:
        if (Touch_IsHeld() || func_02006590()) {
            if (!func_ov020_0225ead0(dialog, 0)) {
                if (func_ov020_0225ec08(dialog) || func_ov020_0225ead0(dialog, 1)) {
                    return 0;
                }
            }
        }
        if (data_02094c60.unk42 & 0x800) {
            return 0;
        }
    }
    return 1;
}
