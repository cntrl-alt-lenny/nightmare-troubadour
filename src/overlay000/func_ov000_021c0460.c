typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x30];
    void (*unk30)(int x, int y, int state);
    char pad34[0x74];
    char unka8[0x34];
    char unkdc[0x40];
    void *unk11c;
    void *unk120;
    char pad124[8];
    u32 kind : 2;
    u32 unk12c_2 : 19;
    u32 choice : 4;
    u32 unk12c_25 : 7;
    u8 unk130;
    u8 menuPhase;
} Story;

typedef struct {
    u8 x;
    u8 y;
    u8 width;
    u8 unk3;
} Window;

typedef struct {
    void *unk0;
    Window window;
} Menu;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern Story data_ov000_0225cf5c;
extern HeapInfo data_02096f64;
extern const short gSinCosTable[];
extern Menu data_ov000_021c7c04[];
extern Unk02094c60 data_02094c60;

extern void func_ov000_021c1c6c(int value);
extern int func_ov000_021c1c34(void);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void func_ov000_021b7ce8(int screen, int first, int second);
extern void func_ov000_021b7c58(int screen, int first, int second);
extern void Ov000_UpdateScreens(void);
extern void func_ov000_021c0fac(int kind);
extern void func_ov000_021c0ac0(void *arg0, void *arg1);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *p);
extern unsigned int Touch_IsHeld(void);
extern void Touch_GetPoint(int *x, int *y);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_02000b40(void *arg0);
extern void func_ov000_021c0e6c(void);
extern int func_02006590(void);
extern void Ov000_HidePlanes(int screen, int planes);
extern void func_ov000_021c1c5c(void);

#define REG_BG2OFS (*(volatile u32 *)0x4000018)
#define REG_BG3OFS (*(volatile u32 *)0x400001c)

void func_ov000_021c0460(void)
{
    Story *story = &data_ov000_0225cf5c;
    int phase = story->menuPhase;

    switch (phase) {
    case 0:
        break;
    case 1:
        func_ov000_021c1c6c(0);
        phase++;
        break;
    case 2:
        if (func_ov000_021c1c34() == 0) {
            void *p;

            Ov000_ShowPlanes(0, 4);
            func_ov000_021b7ce8(0, 4, 0x13);
            func_ov000_021b7c58(0, 0, 0x10);
            Ov000_UpdateScreens();
            func_ov000_021c0fac(story->kind);
            func_ov000_021c0ac0(story->unk11c, story->unk120);
            func_ov000_021c1c6c(0);
            p = story->unk11c;
            if (p != 0) {
                func_02007320(p);
                NNS_FndFreeToExpHeap(data_02096f64.unk2c, p);
            }
            p = story->unk120;
            if (p != 0) {
                func_02007320(p);
                NNS_FndFreeToExpHeap(data_02096f64.unk2c, p);
            }
            story->unk11c = story->unk120 = 0;
            phase++;
        }
        break;
    case 3: {
        int level;
        int fade = story->unk130;
        int offset = -(gSinCosTable[((fade << 6) >> 4) * 2] << 5) >> 12;
        u32 scroll;

        fade += 0x18;
        if (fade > 0xff) {
            fade = 0xff;
            phase++;
        }
        level = fade * 13 / 255;
        func_ov000_021b7c58(0, level, 0x10 - level);
        scroll = (offset << 16) & 0x1ff0000;
        REG_BG2OFS = scroll;
        REG_BG3OFS = scroll;
        story->unk130 = fade;
        break;
    }
    case 4: {
        Window *window = &data_ov000_021c7c04[story->kind].window;
        int choice = story->choice;
        int count = story->kind == 0 ? 2 : 3;
        int touched = 0;

        if (Touch_IsHeld()) {
            int px, py;
            int x = window->x * 8 - 0x12;
            int y = window->y * 8 + 0x20;
            int width = window->width * 8 + 0x12;
            int height = count * 16;

            Touch_GetPoint(&px, &py);
            if (px > x && px < x + width && py > y && py < y + height) {
                choice = (py - y) / 16;
                touched = 1;
            }
        } else if (data_02094c60.unk44 & 0x40) {
            if (choice-- == 0) {
                choice = count - 1;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk44 & 0x80) {
            if (++choice == count) {
                choice = 0;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }

        func_02000b40(story->unka8);
        func_02000b40(story->unkdc);
        if (story->unk30 != 0) {
            int i;
            int x = window->x * 8 - 10;
            int y = window->y * 8 + choice * 16 + 0x22;

            for (i = 0; i < count; i++) {
                story->unk30(x, window->y * 8 + 0x22 + i * 16, 0);
            }
            story->unk30(x, y, touched + 1);
        }

        if (data_02094c60.unk44 & 3) {
            if (data_02094c60.unk44 & 1) {
                Sound_PlayEffect(0x3a, -1, 0, 1);
                func_ov000_021c0e6c();
                phase++;
            } else if ((data_02094c60.unk44 & 2) && story->kind == 0) {
                Sound_PlayEffect(0x46, -1, 0, 1);
                func_ov000_021c0e6c();
                phase++;
                choice = 1;
            }
        } else if (func_02006590()) {
            int px, py;
            int x = window->x * 8;
            int y = window->y * 8 + 0x20;
            int width = window->width * 8;
            int height = count * 16;

            Touch_GetPoint(&px, &py);
            if (px > x && px < x + width && py > y && py < y + height) {
                func_ov000_021c0e6c();
                Sound_PlayEffect(0x3a, -1, 0, 1);
                phase++;
            }
        }
        story->choice = (u8)choice;
        break;
    }
    case 5: {
        int level;
        int fade = story->unk130;
        int offset = -(gSinCosTable[((fade << 6) >> 4) * 2] << 5) >> 12;
        u32 scroll;

        fade -= 0x18;
        if (fade < 0) {
            fade = 0;
            Ov000_HidePlanes(0, 0xc);
            func_ov000_021c1c5c();
            phase++;
        } else {
            level = fade * 13 / 255;
            func_ov000_021b7c58(0, level, 0x10 - level);
        }
        scroll = (offset << 16) & 0x1ff0000;
        REG_BG2OFS = scroll;
        REG_BG3OFS = scroll;
        story->unk130 = fade;
        break;
    }
    case 6:
        if (func_ov000_021c1c34() == 0) {
            phase++;
        }
        break;
    }
    story->menuPhase = phase;
}
