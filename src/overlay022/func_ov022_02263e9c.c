typedef unsigned short u16;

struct SoundEntry;

typedef struct {
    char pad0[0x4c];
    int unk4c;
    int unk50;
    char pad54[0x1130];
    int unk1184;
    int unk1188;
    int unk118c;
    int unk1190;
    int unk1194;
    char pad1198[0x18];
    char unk11b0[4];
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x190];
    int unk190;
} UnkOv022_02268e44;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern UnkOv022_02268e44 data_ov022_02268e44;
extern Unk02094c60 data_02094c60;

extern void func_ov000_021b671c(void *);
extern int func_ov000_021b6bc8(void *);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern void Touch_GetPoint(int *x, int *y);
extern void func_ov022_02264274(void);
extern int func_ov022_02264c3c(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov022_02263e9c(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int x;
    int y;
    int startX;
    int startY;
    int row;

    data_ov022_02268e44.unk190 = 0;
    if (scene->unk4c != 0) {
        return;
    }
    func_ov000_021b671c(scene->unk11b0);
    scene->unk1184 = func_ov000_021b6bc8(scene->unk11b0);

    if (Touch_IsHeld() || func_02006590()) {
        Touch_GetStartPoint(&startX, &startY);
        Touch_GetPoint(&x, &y);
        if (startX >= 0xe8) {
            return;
        }
        if (startY >= 0xa0) {
            if (x < 0x40) {
                return;
            }
            if (x >= 0xc0) {
                return;
            }
            if (y < 0xa7) {
                return;
            }
            if (y >= 0xbf) {
                return;
            }
            scene->unk1190 = 1;
            if (func_02006590()) {
                func_ov022_02264274();
            }
            return;
        }
        if (startX < 0x10) {
            return;
        }
        if (startY < 0x18) {
            return;
        }
        if (startY >= 0xa0) {
            return;
        }
        row = (y - 0x22) / 20;
        if (y >= 0x22 && (y - 0x22) % 20 < 2) {
            scene->unk50 = 1;
            return;
        }
        if (y < 0x22) {
            row = 0;
            scene->unk1194++;
            if (scene->unk1194 % 8 == 0) {
                row = -1;
            }
        } else if (row >= 6) {
            row = 5;
            scene->unk1194++;
            if (scene->unk1194 % 8 == 0) {
                row = 6;
            }
        } else {
            scene->unk1194 = 0;
        }
        row += scene->unk1188;
        if (row < 0) {
            return;
        }
        if (row >= func_ov022_02264c3c()) {
            return;
        }
        if (scene->unk118c != row) {
            scene->unk118c = row;
            Sound_PlayEffect(0x38, -1, 0, 1);
        }
        if (scene->unk118c < scene->unk1184) {
            scene->unk1184 = scene->unk118c;
        } else if (scene->unk118c > scene->unk1184 + 5) {
            scene->unk1184 = scene->unk118c - 5;
        }
        return;
    }

    if (data_02094c60.unk44 & 1) {
        scene->unk1190 = 1;
        func_ov022_02264274();
        if (scene->unk118c < scene->unk1184) {
            scene->unk1184 = scene->unk118c;
        } else if (scene->unk118c > scene->unk1184 + 5) {
            scene->unk1184 = scene->unk118c - 5;
        }
        return;
    }
    if (!(data_02094c60.unk46 & 0xc0)) {
        return;
    }
    if ((data_02094c60.unk46 & 0x40) && scene->unk118c > 0) {
        scene->unk118c--;
        Sound_PlayEffect(0x38, -1, 0, 1);
    }
    if ((data_02094c60.unk46 & 0x80) && scene->unk118c < func_ov022_02264c3c() - 1) {
        scene->unk118c++;
        Sound_PlayEffect(0x38, -1, 0, 1);
    }
    if (scene->unk118c < scene->unk1184) {
        scene->unk1184 = scene->unk118c;
    } else if (scene->unk118c > scene->unk1184 + 5) {
        scene->unk1184 = scene->unk118c - 5;
    }
}
