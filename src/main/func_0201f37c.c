typedef struct Matrix43 {
    int m[4][3];
} Matrix43;

extern Matrix43 data_0219090c;

int func_0201f37c(const Matrix43 *src) {
    data_0219090c = *src;
    return 1;
}
