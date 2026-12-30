typedef unsigned int u32;

typedef struct {
    char pad0[0xa4];
    int unkA4;
    int unkA8;
    int unkAC;
} Unk_02282ac8;

typedef struct {
    int enabled;
    int visible;
} Ov020DuelStatus;

typedef struct Ov020CardText Ov020CardText;

extern Unk_02282ac8 data_ov020_02282ac8;
extern Ov020DuelStatus data_ov020_02283560;
extern Ov020CardText data_ov020_022835c4;
extern u32 data_02093e54;
extern u32 data_02067c84;

extern void func_ov020_0226e7d4(Ov020DuelStatus *status, int visible);
extern void func_ov020_0226eca8(Ov020CardText *text, int visible);

void Ov020_SetCardTextView(int showText) {
    data_ov020_02282ac8.unkA4 = showText;
    if (showText != 0) {
        func_ov020_0226e7d4(&data_ov020_02283560, 0);
        func_ov020_0226eca8(&data_ov020_022835c4, 1);
        data_02093e54 = 1;
        data_02067c84 = 0;
    } else {
        func_ov020_0226eca8(&data_ov020_022835c4, 0);
        func_ov020_0226e7d4(&data_ov020_02283560, 1);
        data_02093e54 = 0;
        data_02067c84 = 1;
    }
}
