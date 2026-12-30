typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry SoundEntry;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[4];
    int unk48;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Unk02094c60 data_02094c60;

extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern void Touch_GetPoint(int *x, int *y);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

int func_ov022_02261378(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int isPressed = 0;
    int x, y, startY;

    if (Touch_IsHeld() != 0 || func_02006590() != 0) {
        Touch_GetStartPoint(&x, &startY);
        Touch_GetPoint(&x, &y);
        if (startY >= 0xa0 && y >= 0xa2 && x >= 0xe4 && x < 0xfc) {
            isPressed = 1;
            if (func_02006590() != 0) {
                scene->unk40 = 9;
                Sound_PlayEffect(0x42, -1, 0, isPressed);
            }
        }
    } else if (data_02094c60.unk44 & 2) {
        isPressed = 1;
        scene->unk40 = 9;
        Sound_PlayEffect(0x42, -1, 0, isPressed);
    }
    return isPressed;
}
