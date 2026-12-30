typedef unsigned int u32;

/* Two columns of one table of 8-byte rows, each with its own symbol. */
typedef struct OverlayId {
    u32 id;
    int pad4;
} OverlayId;

typedef struct OverlayKind {
    int kind;
    int pad4;
} OverlayKind;

extern OverlayId data_02067cb8[];
extern OverlayKind data_02067cbc[];

extern int FS_SetDefaultDMA(int newval);
extern int func_0204eca8(int target, u32 id);

int func_020071f8(int index) {
    if (data_02067cbc[index].kind == 1) {
        FS_SetDefaultDMA(-1);
    } else {
        FS_SetDefaultDMA(2);
    }
    return func_0204eca8(0, data_02067cb8[index].id);
}
