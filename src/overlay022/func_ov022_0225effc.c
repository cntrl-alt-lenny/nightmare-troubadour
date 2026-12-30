typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
} Ov000Obj;

typedef struct {
    char pad0[4];
    u16 unk4;
} Unk_0225f13c_8;

typedef struct {
    int unk0;
    int unk4;
    Unk_0225f13c_8 *unk8;
} Unk_0225f13c_20;

typedef struct {
    int unk0;
    char pad4[0xc];
    Ov000Obj unk10;
    char pad18[8];
    Unk_0225f13c_20 *unk20;
} Unk_0225f13c;

typedef struct {
    int unk0;
    int unk4;
} Unk_0225f3e4;

typedef struct {
    int unk0;
    char pad4[0x40];
    int unk44;
    char pad48[0x2a60];
    Unk_0225f3e4 unk2aa8;
} UnkOv022_02267e44;

#define REG_BG3OFS (*(volatile u32 *)0x0400001c)
#define REG_BG3OFS_SUB (*(volatile u32 *)0x0400101c)

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Unk_0225f3e4 data_ov022_0226a8ec;
extern Unk_0225f13c data_ov022_0226aa2c;

extern int Wireless_GetLinkLevel(void);
extern int Wireless_GetActivity(void);
extern void func_ov022_0225f3e4(Unk_0225f3e4 *arg0, int arg1, int x, int y, int arg4, int arg5);
extern void func_ov022_0225f13c(Unk_0225f13c *arg0, int x, int y, u32 frame);
extern void func_ov022_0225f9dc(void);

void func_ov022_0225effc(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int icon;

    func_ov022_0225f3e4(&data_ov022_0226a8ec, 1, 0xf0, 0, 0, Wireless_GetLinkLevel() + 8);
    func_ov022_0225f13c(&data_ov022_0226aa2c, 0x80, 0x5a, scene->unk0);
    REG_BG3OFS = (scene->unk0 / 4) & 0x1ff;
    REG_BG3OFS_SUB = (scene->unk0 / 4) & 0x1ff;
    icon = 1;
    switch (scene->unk44) {
    case 1:
        switch (Wireless_GetActivity()) {
        case 4:
            icon = 6;
            break;
        case 5:
            icon = 6;
            break;
        default:
            icon = 2;
            break;
        }
        break;
    case 2:
        switch (Wireless_GetActivity()) {
        case 1:
            icon = 3;
            break;
        case 2:
            icon = 4;
            break;
        }
        break;
    case 3:
        icon = 5;
        break;
    }
    func_ov022_0225f3e4(&scene->unk2aa8, 1, 0x68, 0x40, 0, icon);
    func_ov022_0225f9dc();
}
