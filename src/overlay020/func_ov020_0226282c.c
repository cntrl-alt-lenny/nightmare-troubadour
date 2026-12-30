typedef unsigned int u32;

typedef struct {
    int active;
    int unk4;
    int label;
    int x;
    int y;
    int unk14;
    int unk18;
    int unk1c;
} DialogButton;

typedef struct {
    char pad0[0xac];
    int unkAC;
} Unk_02282ac8;

typedef struct {
    int unk0;
    int unk4;
} Unk_02282c80;

typedef struct {
    char pad0[0x9b8];
    int unk9b8;
} Unk_0228204c;

typedef struct SoundEntry SoundEntry;

extern Unk_02282ac8 data_ov020_02282ac8;
extern Unk_02282c80 data_ov020_02282c80;
extern Unk_0228204c data_ov020_0228204c;

extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_0226282c(DialogButton *button) {
    if (button->label >= 15) {
        button->unk18 = 15;
        data_ov020_02282ac8.unkAC = data_ov020_02282ac8.unkAC < 2 ? 2 : data_ov020_02282ac8.unkAC;
        if (data_ov020_02282c80.unk4 == 3) {
            Sound_PlayEffect(0x4c, -1, 0, 3);
        } else {
            Sound_PlayEffect(0x38, -1, 0, 3);
        }
    } else {
        button->unk18 = 1;
        data_ov020_02282ac8.unkAC = data_ov020_02282ac8.unkAC < 16 ? 16 : data_ov020_02282ac8.unkAC;
        switch (button->label) {
        case 1:
            Sound_PlayEffect(0x42, -1, 0, 1);
            return;
        case 14:
            if (button->unk1c == data_ov020_0228204c.unk9b8) {
                Sound_PlayEffect(0x42, -1, 0, 1);
            } else {
                Sound_PlayEffect(0x3a, -1, 0, 1);
            }
            return;
        default:
            Sound_PlayEffect(0x3a, -1, 0, 1);
            return;
        }
    }
}
