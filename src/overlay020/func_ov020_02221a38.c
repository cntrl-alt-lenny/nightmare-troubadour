int func_ov020_02221a38(int *values, int index, int target, int limit) {
    for (; index >= 0; index--) {
        int value = values[index];

        if (value < target) {
            if (index != 0 && func_ov020_02221a38(values, index - 1, target - value,
                    limit < value ? limit : value)) {
                return 1;
            }
        } else if (value < target + limit) {
            return 1;
        }
    }
    return 0;
}
