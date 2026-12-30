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

extern OverlayId data_02067078[];
extern OverlayKind data_0206707c[];

extern int FS_SetDefaultDMA(int newval);
extern int func_0204e01c(int target, u32 id);

int func_0200711c(int index) {
    if (data_0206707c[index].kind == 1) {
        FS_SetDefaultDMA(-1);
    } else {
        FS_SetDefaultDMA(2);
    }
    return func_0204e01c(0, data_02067078[index].id);
}
