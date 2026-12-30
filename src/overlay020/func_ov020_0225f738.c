typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 14;
    u32 unk0_14 : 1;
    u32 unk0_15 : 17;
} Ov020CardWord;

typedef struct {
    int unk0;
    int unk4;
    u32 unk8;
    int unkc;
    int unk10;
    char pad14[8];
    int unk1c;
    char pad20[0x1c];
    int unk3c;
} Dialog;

extern Ov020CardWord *Ov020_GetListCard(int index);
extern int func_ov020_021b9e9c(void);
extern int func_ov020_022624c0(Dialog *dialog, int index);

int func_ov020_0225f738(Dialog *dialog, int index) {
    int limit;

    switch (dialog->unk4) {
    case 3:
        return Ov020_GetListCard(index)->unk0_14;
    case 5:
        return (dialog->unk8 >> index) & 1;
    case 6:
        if (dialog->unk3c && dialog->unk3c == index + 1) {
            return 0;
        }
        return ((u16)(dialog->unk8 >> 16) >> index) & 1;
    case 9:
        if (dialog->unk3c && dialog->unk3c == index + 1) {
            return 0;
        }
        return 1;
    }
    if (dialog->unk4 < 0) {
        limit = func_ov020_021b9e9c();
        if (limit > 1) {
            switch (dialog->unk10) {
            case 0:
                if (-dialog->unk4 < 0x27) {
                    return dialog->unk3c == limit;
                }
                return dialog->unk3c > 0;
            case 1:
                if (func_ov020_022624c0(dialog, dialog->unk1c) == 0) {
                    if (dialog->unk3c < func_ov020_021b9e9c()) {
                        return 1;
                    }
                }
                return 0;
            case 2:
                return func_ov020_022624c0(dialog, dialog->unk1c) > 0;
            }
        }
    }
    return 1;
}
