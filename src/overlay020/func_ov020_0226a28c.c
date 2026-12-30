typedef unsigned short u16;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 unkE : 2;
} Ov020Selection;

typedef struct {
    u16 active;
    Ov020Selection selection;
    char pad4[0x28];
    int actions[5];
    int unk40[5];
    int unk54[5];
    int current;
    int pressed;
    int timer;
} Ov020ActionMenu;

typedef struct {
    char pad0[0x90];
    Ov020Selection unk90;
} Unk_022833c4;

typedef struct {
    char pad0[0xa4];
    int unkA4;
    int unkA8;
    int unkAC;
} Unk_02282ac8;

typedef struct {
    int unk0;
} Unk_02282c80;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

struct SoundEntry;

extern Unk_022833c4 data_ov020_022833c4;
extern Unk_02282ac8 data_ov020_02282ac8;
extern Unk_02282c80 data_ov020_02282c80;
extern Unk02094c60 data_02094c60;

extern int func_ov020_0222c148(int player, int area, int index);
extern void func_ov020_0226ab50(Ov020ActionMenu *menu, int mask);
extern void func_ov020_0226acb4(Ov020ActionMenu *menu, int button, int action);
extern void Ov020_SetCardTextView(int view);
extern void func_ov020_0222c080(void);
extern void func_ov020_0226a980(Ov020ActionMenu *menu, int active);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern int func_ov020_0225ecec(Unk_02282c80 *dialog);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern int func_ov020_0226ac7c(void *unused, int x);
extern void Touch_GetPoint(int *x, int *y);
extern void func_ov020_0226a898(Ov020ActionMenu *menu, int index);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int isSameSelection(const Ov020Selection *a, const Ov020Selection *b) {
    return *(const u16 *)a == *(const u16 *)b;
}

static inline int isBusy(void) {
    return data_ov020_02282ac8.unkAC > 0;
}

static inline void setMinimumDelay(int minimum) {
    int delay = data_ov020_02282ac8.unkAC;

    if (delay < minimum) {
        delay = minimum;
    }
    data_ov020_02282ac8.unkAC = delay;
}

void func_ov020_0226a28c(Ov020ActionMenu *menu) {
    int i;
    int old;

    if (menu->active != 0) {
        Ov020Selection selection = data_ov020_022833c4.unk90;

        if (!isSameSelection(&menu->selection, &selection)) {
            menu->selection = selection;
            menu->current = 0;
            func_ov020_0226ab50(menu, func_ov020_0222c148(selection.player, selection.area,
                    selection.index));
            setMinimumDelay(1);
        }
    }
    for (i = 0; i < 5; i++) {
        if (menu->actions[i] != menu->unk40[i]) {
            menu->unk54[i] -= menu->unk54[i] > 0 ? 1 : 0;
            if (menu->unk54[i] == 0 || menu->actions[i] < 0) {
                func_ov020_0226acb4(menu, i, menu->unk40[i]);
            }
        }
        if (menu->actions[i] == menu->unk40[i] && menu->unk54[i] < 4 && menu->actions[i] >= 0) {
            menu->unk54[i]++;
        }
    }
    if (menu->active == 0) {
        return;
    }
    if (menu->timer > 0) {
        menu->timer--;
        if (menu->timer != 0) {
            return;
        }
        if (menu->current == 0) {
            int view = data_ov020_02282ac8.unkA4 == 0 ? 1 : 0;

            Ov020_SetCardTextView(view);
            menu->unk40[0] = view + 0xd;
            func_ov020_0226acb4(menu, 0, menu->unk40[0]);
        } else if (menu->current == 4) {
            func_ov020_0222c080();
            func_ov020_0226a980(menu, 0);
        } else {
            int action = menu->unk40[menu->current];

            if (action < 0) {
                return;
            }
            if (action >= 0xd) {
                return;
            }
            func_ov020_0222c098(menu->selection.player, menu->selection.area,
                    menu->selection.index, action);
            func_ov020_0226a980(menu, 0);
        }
        return;
    }
    menu->pressed = 0;
    switch (isBusy()) {
    case 0:
        break;
    default:
        return;
    }
    if (func_ov020_0225ecec(&data_ov020_02282c80)) {
        return;
    }
    old = menu->current;
    if (Touch_IsHeld() || func_02006590()) {
        int x;
        int y;

        Touch_GetStartPoint(&x, &y);
        if (func_ov020_0226ac7c(menu, x)) {
            int row;

            if (data_ov020_02282ac8.unkA8 != 1) {
                if (data_ov020_02282c80.unk0 == 0) {
                    old = -1;
                }
                data_ov020_02282ac8.unkA8 = 1;
            }
            Touch_GetPoint(&x, &y);
            row = y / 36;
            if (func_ov020_0226ac7c(menu, x) && y < 0xb0 && y % 36 < 0x20 && menu->unk40[row] >= 0) {
                menu->current = row;
                menu->pressed = 1;
                if (func_02006590()) {
                    func_ov020_0226a898(menu, menu->current);
                    return;
                }
            }
        }
    } else if (data_ov020_02282ac8.unkA8 == 1) {
        if (menu->current < 0) {
            menu->current = 0;
        }
        if (data_02094c60.unk46 & 0x60) {
            do {
                menu->current = (menu->current + 4) % 5;
            } while (menu->unk40[menu->current] < 0);
        }
        if (data_02094c60.unk46 & 0x90) {
            do {
                menu->current = (menu->current + 1) % 5;
            } while (menu->unk40[menu->current] < 0);
        }
        if (data_02094c60.unk44 & 0x400) {
            func_ov020_0226a898(menu, 0);
            return;
        }
        if (data_02094c60.unk44 & 1) {
            func_ov020_0226a898(menu, menu->current);
            return;
        }
        if (data_02094c60.unk44 & 2) {
            data_ov020_02282ac8.unkA8 = 0;
            setMinimumDelay(4);
            Sound_PlayEffect(0x42, -1, 0, 1);
            return;
        }
    }
    if (old != menu->current) {
        Sound_PlayEffect(0x38, -1, 0, 3);
    }
}
