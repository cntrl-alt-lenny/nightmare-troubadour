typedef struct {
    unsigned char pad0[0xbfd];
    unsigned char unkbfd;
} UnkStruct_0227d6c8;

extern UnkStruct_0227d6c8 data_ov011_0227da00;
extern int func_ov011_0226b618(int param0);
extern int func_ov011_0226b3ec(int param0);

int func_ov011_0226b39c(void) {
    UnkStruct_0227d6c8 *ptr = &data_ov011_0227da00;
    int state = ptr->unkbfd;
    int flags = 0;

    if (state != 0) {
        flags |= func_ov011_0226b618(state);
        flags |= func_ov011_0226b3ec(state) << 1;
        if (flags == 3) {
            state = 0;
        } else {
            state++;
        }
    }
    ptr->unkbfd = state;
    return 1;
}
