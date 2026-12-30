typedef unsigned char u8;
typedef unsigned int u32;
typedef int BOOL;

typedef struct {
    u32 unk0;
    char unk4;
    char pad5;
    char unk6[0x11];
    char unk17;
    char pad18[0x10];
} ListRow;

typedef struct {
    char pad0[0x48];
    int unk48;
    char pad4c[0xc];
    int unk58;
    char pad5c[0x14];
    int unk70;
    char pad74[4];
    int unk78;
    char pad7c[0x18];
    int unk94;
    int unk98;
    ListRow unk9c[4];
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x5cc];
    u8 unk5cc_0 : 3;
    u8 unk5cc_3 : 3;
} Struct_02096fa8;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Struct_02096fa8 data_02096fa8;
extern char data_02097575[];
extern u8 data_ov022_02267b90[];

extern char *strcpy(char *dst, const char *src);
extern int func_ov022_0226145c(void);
extern int func_ov022_02261378(void);
extern BOOL Wireless_IsConnected(void);
extern void func_ov022_02261210(void);
extern void func_ov022_0226170c(int arg0, int arg1);

void func_ov022_022610d0(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int button = 2;
    int isReturnPressed = 0;
    ListRow *row;
    int i;

    scene->unk94 = -1;
    if (scene->unk70 <= 0x100) {
        return;
    }
    scene->unk98 = 0;
    row = &scene->unk9c[0];
    row->unk0 = 5;
    row->unk4 = data_02096fa8.unk5cc_3;
    strcpy(row->unk6, data_02097575);
    row->unk17 = data_ov022_02267b90[0];
    for (i = 1; i < 4; i++) {
        scene->unk9c[i].unk0 = 0;
    }
    switch (scene->unk48) {
    case 2:
        if (scene->unk58 != 0) {
            scene->unk48++;
        } else if (scene->unk70 == 0x200) {
            button = func_ov022_0226145c();
            isReturnPressed = func_ov022_02261378();
        }
        break;
    case 3:
        if (Wireless_IsConnected() == 0) {
            scene->unk58 = 0;
            scene->unk48--;
        } else if (scene->unk70 == 0x200 && scene->unk78 == 5) {
            func_ov022_02261210();
        }
        break;
    }
    func_ov022_0226170c(button, isReturnPressed);
}
