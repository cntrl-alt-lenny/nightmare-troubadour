/* Excess levels must be strictly less than the smallest tribute level.
 * With a limit of one, only an exact total succeeds. */
int Ov020_CanCompleteRitualLevels(int *levels, int last, int remaining, int limit) {
    if (last >= 0) {
        int upper = remaining + limit;
        do {
            int level = levels[last];
            if (level < remaining) {
                if (last != 0) {
                    int nextLimit = (limit < level) ? limit : level;
                    if (Ov020_CanCompleteRitualLevels(
                                levels, last - 1, remaining - level, nextLimit) != 0) {
                        return 1;
                    }
                }
            } else {
                if (level < upper) {
                    return 1;
                }
            }
            last--;
        } while (last >= 0);
    }
    return 0;
}
