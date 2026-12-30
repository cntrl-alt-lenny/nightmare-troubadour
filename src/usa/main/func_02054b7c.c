extern double func_0205b1c0(double x, int *exponent);
extern double func_0205b280(double x, int n);

double func_02054b7c(double x, int n) {
    int exponent;
    double fraction = func_0205b1c0(x, &exponent);

    exponent += n;
    return func_0205b280(fraction, exponent);
}
