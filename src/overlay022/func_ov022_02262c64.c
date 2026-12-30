typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry SoundEntry;

typedef struct {
    char pad0[0x40];
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    char pad50[0x1a4];
    int unk1f4;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Unk02094c60 data_02094c60;

extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern void func_02019c18(void);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

int func_ov022_02262c64(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int isPressed = 0;
    int x, y;

    if (scene->unk4c != 0) {
        return isPressed;
    }
    if (scene->unk1f4 != 0) {
        return isPressed;
    }
    if (Touch_IsHeld() != 0 || func_02006590() != 0) {
        Touch_GetPoint(&x, &y);
        if (x >= 0xdc && x < 0xf4 && y >= 8 && y < 0x20) {
            isPressed = 1;
            if (func_02006590() != 0) {
                func_02019c18();
                scene->unk40 = 0;
                Sound_PlayEffect(0x42, -1, 0, isPressed);
            }
        }
    } else if (data_02094c60.unk44 & 0x400) {
        isPressed = 1;
        func_02019c18();
        scene->unk40 = 0;
        Sound_PlayEffect(0x42, -1, 0, isPressed);
    }
    return isPressed;
}
