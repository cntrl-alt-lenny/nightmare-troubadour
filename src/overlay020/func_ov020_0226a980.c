typedef unsigned short u16;

typedef struct {
    u16 active;
    u16 unk2_0 : 1;
    u16 area : 5;
    u16 unk2_6 : 10;
    char pad4[0x28];
    int actions[5];
    int unk40[5];
    int unk54[5];
    int unk68;
    int unk6c;
    int unk70;
} Ov020ActionMenu;

typedef struct {
    char pad0[0xa4];
    int unkA4;
    int unkA8;
    int unkAC;
} Unk_02282ac8;

typedef struct Unk_02282ec4 Unk_02282ec4;

extern Unk_02282ac8 data_ov020_02282ac8;
extern Unk_02282ec4 data_ov020_02282ec4;
extern void func_ov020_022679bc(Unk_02282ec4 *arg0);

void func_ov020_0226a980(Ov020ActionMenu *menu, int active) {
    int i = 0;

    menu->active = active;
    menu->unk70 = 0;
    menu->area = 0x1f;
    if (menu->active != 0) {
        for (; i < 5; i++) {
            menu->unk40[i] = -1;
            menu->actions[i] = menu->unk40[i];
            menu->unk54[i] = 0;
        }
        menu->unk40[0] = data_ov020_02282ac8.unkA4 + 0xd;
        func_ov020_022679bc(&data_ov020_02282ec4);
    } else {
        for (i = 0; i < 5; i++) {
            menu->unk40[i] = -1;
        }
    }
}
