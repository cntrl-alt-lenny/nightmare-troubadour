typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x4c];
    int unk4c;
    char pad50[0x1a4];
    int unk1f4;
    int unk1f8;
    int unk1fc;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Unk02094c60 data_02094c60;

extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern int func_ov022_02262ea8(void);
extern u32 Touch_IsPressed(void);
extern void func_ov022_02262e28(int choice);
extern void func_ov022_02262dbc(void);
extern int func_ov022_02262be4(void);
extern void func_ov022_02262d68(void);

void func_ov022_02262938(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    if (scene->unk4c != 0) {
        return;
    }
    if (scene->unk1f4 == 0) {
        if (Touch_IsHeld() || func_02006590()) {
            int x, y;
            int row;

            Touch_GetPoint(&x, &y);
            if (y < 0x48) {
                return;
            }
            if (y >= 0xa8) {
                return;
            }
            if (x < 0x48) {
                return;
            }
            if (x >= 0xef) {
                return;
            }
            row = (y - 0x48) / 24;
            if (row == 3) {
                row += func_ov022_02262ea8();
            }
            if (Touch_IsPressed()) {
                func_ov022_02262e28(row);
            }
            if (scene->unk1fc != row) {
                return;
            }
            if (func_02006590()) {
                func_ov022_02262dbc();
            }
        } else {
            if (data_02094c60.unk44 & 1) {
                func_ov022_02262dbc();
            } else {
                u32 keys = data_02094c60.unk46;

                if (keys & 0xc0) {
                    if (keys & 0x40) {
                        int choice = scene->unk1fc;

                        func_ov022_02262e28(choice - 1 - (choice == 4));
                    } else if (keys & 0x80) {
                        func_ov022_02262e28(scene->unk1fc + 1);
                    }
                }
            }
        }
    } else {
        if (func_ov022_02262be4()) {
            return;
        }
        if (Touch_IsHeld() || func_02006590()) {
            int x, y;
            int row;

            Touch_GetPoint(&x, &y);
            if (y < 0x48) {
                return;
            }
            if (y >= 0xa8) {
                return;
            }
            if (x < 0x48) {
                return;
            }
            if (x >= 0xef) {
                return;
            }
            row = (y - 0x48) / 24;
            if (row == 3) {
                row += func_ov022_02262ea8();
            }
            if (scene->unk1fc == row) {
                return;
            }
            if (func_02006590()) {
                func_ov022_02262d68();
            }
        } else {
            if (data_02094c60.unk44 & 2) {
                func_ov022_02262d68();
            }
        }
    }
}
