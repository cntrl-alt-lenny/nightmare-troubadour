typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char pad0[0x4c];
    int unk4c;
    char pad50[0x2c];
    int unk7c;
} Unk_ov021_022622e0;

typedef struct {
    char pad0[0xc10];
    int unkC10;
} SharedState;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

struct SoundEntry;

extern SharedState gSharedState;
extern int data_02094d74[];
extern Unk_ov021_022622e0 data_ov021_022622e0;
extern Unk02094c60 data_02094c60;

extern BOOL Wireless_IsParent(void);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern Point func_ov021_02260f40(int arg0);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

int func_ov021_02260d60(void) {
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;

    if (data_02094d74[gSharedState.unkC10] == 1) {
        work->unk4c = Wireless_IsParent() ? 0 : 1;
        return 1;
    }
    if (Touch_IsHeld() || func_02006590()) {
        Point touch;
        int i;

        Touch_GetPoint(&touch.x, &touch.y);
        for (i = 4; i < 7; i++) {
            Point pos = func_ov021_02260f40(i);
            int dy = pos.y - touch.y;
            int dx = pos.x - touch.x;

            if (dx * dx + dy * dy <= 0x17c) {
                int index = (i - 2) % 3;

                if (work->unk4c != index) {
                    Sound_PlayEffect(0x38, -1, 0, 3);
                }
                work->unk4c = index;
                return func_02006590();
            }
        }
        work->unk7c = 1;
        return 0;
    }
    if (data_02094c60.unk46 & 0x10) {
        work->unk4c = (work->unk4c + 1) % 3;
        Sound_PlayEffect(0x38, -1, 0, 3);
    } else if (data_02094c60.unk46 & 0x20) {
        work->unk4c = (work->unk4c + 2) % 3;
        Sound_PlayEffect(0x38, -1, 0, 3);
    }
    return data_02094c60.unk44 & 1;
}
