extern double func_0205beac(double x, int *exponent);
extern double func_0205bf6c(double x, int n);

double func_02055818(double x, int n) {
    int exponent;
    double fraction = func_0205beac(x, &exponent);

    exponent += n;
    return func_0205bf6c(fraction, exponent);
}
