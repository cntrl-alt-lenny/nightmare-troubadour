extern double func_0205b180(double x, int *exponent);
extern double func_0205b240(double x, int n);

double func_02054b3c(double x, int n) {
    int exponent;
    double fraction = func_0205b180(x, &exponent);

    exponent += n;
    return func_0205b240(fraction, exponent);
}
