typedef struct {
    char pad0[0xa10];
    int unka10;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

int func_ov020_0226ac50(unsigned short *active) {
    if (*active != 0) {
        if (data_ov020_0228204c.unka10 == 1) {
            return 1;
        }
    }
    return 0;
}
