typedef struct {
    char pad0[0xb6c];
    int unkb6c;
} Struct_02094160;

extern Struct_02094160 gSharedState;
extern int data_ov020_0227d744[];

int func_ov020_02256dcc(void) {
    return data_ov020_0227d744[gSharedState.unkb6c];
}
