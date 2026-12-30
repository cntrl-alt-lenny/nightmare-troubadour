typedef struct UnkStruct_02019a88 UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_020191ac(int a);

int func_02019154(int a) {
    func_02019a88();
    if (func_020191ac(a) == 0) {
        return 0;
    }
    return (func_020191ac(a) * 4 + 13) / 27 + 1;
}
