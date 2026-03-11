#include <stdio.h>
#include <math.h>

#define MAX 10

// Gaussian elimination solver for n equations and n unknowns
void gaussianElimination(int n, double mat[MAX][MAX], double b[MAX], double coeff[MAX]) {
    int i, j, k, maxRow;
    double factor, temp;

    // Forward elimination
    for (i = 0; i < n; i++) {
        // Partial pivoting
        maxRow = i;
        for (k = i + 1; k < n; k++) {
            if (fabs(mat[k][i]) > fabs(mat[maxRow][i]))
                maxRow = k;
        }
        // Swap rows in mat
        for (j = 0; j < n; j++) {
            temp = mat[i][j];
            mat[i][j] = mat[maxRow][j];
            mat[maxRow][j] = temp;
        }
        // Swap corresponding b values
        temp = b[i];
        b[i] = b[maxRow];
        b[maxRow] = temp;

        // Eliminate below
        for (k = i + 1; k < n; k++) {
            factor = mat[k][i] / mat[i][i];
            for (j = i; j < n; j++) {
                mat[k][j] -= factor * mat[i][j];
            }
            b[k] -= factor * b[i];
        }
    }

    // Back substitution
    for (i = n - 1; i >= 0; i--) {
        coeff[i] = b[i];
        for (j = i + 1; j < n; j++) {
            coeff[i] -= mat[i][j] * coeff[j];
        }
        coeff[i] /= mat[i][i];
    }
}

// Evaluate polynomial at x using computed coefficients
double evaluatePolynomial(int n, double coeff[MAX], double x) {
    double result = 0, x_power = 1;
    int i;
    for (i = 0; i < n; i++) {
        result += coeff[i] * x_power;
        x_power *= x;
    }
    return result;
}

int main() {
    int n, i, j;
    double x[MAX], y[MAX], mat[MAX][MAX], coeff[MAX], xp;

    printf("Enter number of data points (max %d): ", MAX);
    scanf("%d", &n);

    printf("Enter x and y values:\n");
    for (i = 0; i < n; i++) {
        scanf("%lf %lf", &x[i], &y[i]);
    }

    // Build Vandermonde matrix
    for (i = 0; i < n; i++) {
        double val = 1;
        for (j = 0; j < n; j++) {
            mat[i][j] = val;
            val *= x[i];
        }
    }

    // Solve system to get polynomial coefficients
    gaussianElimination(n, mat, y, coeff);

    printf("Enter x to interpolate: ");
    scanf("%lf", &xp);

    double yp = evaluatePolynomial(n, coeff, xp);

    printf("Interpolated value at x = %.6lf is: %.6lf\n", xp, yp);

    printf("Polynomial coefficients (a0 + a1*x + ...):\n");
    for (i = 0; i < n; i++) {
        printf("a%d = %.6lf\n", i, coeff[i]);
    }

    return 0;
}