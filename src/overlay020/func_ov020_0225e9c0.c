typedef unsigned short u16;
typedef unsigned int u32;

typedef union {
    u32 all;
    struct {
        u16 unk0;
        u16 unk2;
    } half;
} SortEntry;

typedef struct {
    char pad0[0x58];
    SortEntry *unk58;
    SortEntry *unk5c;
} ListView;

void func_ov020_0225e9c0(ListView *list, int lo, int hi) {
    int mid, i, leftIndex, leftCount;

    if (lo >= hi) {
        return;
    }
    mid = (lo + hi) >> 1;
    func_ov020_0225e9c0(list, lo, mid);
    func_ov020_0225e9c0(list, mid + 1, hi);
    leftCount = 0;
    for (i = lo; i <= mid; i++) {
        list->unk5c[leftCount++].all = list->unk58[i].all;
    }
    i = mid + 1;
    leftIndex = 0;
    while (i <= hi && leftIndex < leftCount) {
        if (list->unk5c[leftIndex].half.unk2 <= list->unk58[i].half.unk2) {
            list->unk58[lo++].all = list->unk5c[leftIndex++].all;
        } else {
            list->unk58[lo++].all = list->unk58[i++].all;
        }
    }
    while (leftIndex < leftCount) {
        list->unk58[lo++].all = list->unk5c[leftIndex++].all;
    }
}
