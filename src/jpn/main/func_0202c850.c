extern void *data_021a9d94;

int func_0202c850(int id, int wantSize) {
    int base;
    unsigned char *p;
    int count;
    int end;
    int i;
    int sum;

    p = (unsigned char *)data_021a9d94;
    if (p == 0) {
        return -1;
    }
    id = id & 0xffff;
    end = 0;
    for (;;) {
        end += 32;
        base = *(int *)p;
        p += 4;
        if (end >= id) {
            break;
        }
        if (base >= 0) {
            p += 32 * sizeof(unsigned short);
        }
    }
    if (base < 0) {
        return -1;
    }
    if (wantSize != 0) {
        int size = ((unsigned short *)p)[id % 32u];
        return size == 0xffff ? -1 : size;
    }
    sum = 0;
    i = 0;
    count = id % 32u;
    do {
        int size = ((unsigned short *)p)[i];
        i++;
        if (size != 0xffff) {
            sum += size;
        }
    } while (i < count);
    return base + sum;
}
