#include <stdio.h>
#include <math.h>

#define MAX 20

int main()
{
    int n, totalPoints;
    double x[MAX], y[MAX], xp;

    printf("Enter total number of data points: ");
    scanf("%d", &totalPoints);

    printf("Enter x values:\n");
    for (int i = 0; i < totalPoints; i++)
    {
        scanf("%lf", &x[i]);
    }

    printf("Enter corresponding y values:\n");
    for (int i = 0; i < totalPoints; i++)
    {
        scanf("%lf", &y[i]);
    }

    printf("Enter degree of interpolating polynomial: ");
    scanf("%d", &n);

    if (n >= totalPoints)
    {
        printf("Polynomial degree must be less than number of data points.\n");
        return 1;
    }

    printf("Enter value of x to interpolate: ");
    scanf("%lf", &xp);

    // Step 1: Find the closest (n+1) points
    int closest = 0;
    double minDiff = fabs(xp - x[0]);
    for (int i = 1; i < totalPoints; i++)
    {
        if (fabs(xp - x[i]) < minDiff)
        {
            minDiff = fabs(xp - x[i]);
            closest = i;
        }
    }

    int start = closest - n / 2;
    if (start < 0)
        start = 0;
    if (start + n >= totalPoints)
        start = totalPoints - n - 1;

    double a[MAX][MAX + 2]; // Augmented matrix: n+1 rows, n+2 columns (including augmented)
    double coeff[MAX];

    // Step 2: Build the augmented matrix
    printf("\nBuilding the augmented matrix using selected points:\n");
    for (int i = 0; i <= n; i++)
    {
        double xi = x[start + i];
        double yi = y[start + i];
        printf("Using point (%.6lf, %.6lf)\n", xi, yi);

        for (int j = 0; j <= n; j++)
        {
            a[i][j] = pow(xi, j);
        }
        a[i][n + 1] = yi;
    }

    printf("\nInitial Augmented Matrix:\n");
    for (int i = 0; i <= n; i++)
    {
        for (int j = 0; j <= n + 1; j++)
        {
            printf("%12.4lf ", a[i][j]);
        }
        printf("\n");
    }

    // Step 3: Forward Elimination
    for (int k = 0; k <= n - 1; k++)
    {
        if (a[k][k] == 0.0)
        {
            printf("Zero pivot found. Gaussian elimination fails.\n");
            return -1;
        }

        for (int i = k + 1; i <= n; i++)
        {
            double factor = a[i][k] / a[k][k];
            for (int j = k; j <= n + 1; j++)
            {
                a[i][j] -= factor * a[k][j];
            }
        }

        printf("\nAfter eliminating column %d:\n", k + 1);
        for (int i = 0; i <= n; i++)
        {
            for (int j = 0; j <= n + 1; j++)
            {
                printf("%12.4lf ", a[i][j]);
            }
            printf("\n");
        }
    }

    // Step 4: Back Substitution
    coeff[n] = a[n][n + 1] / a[n][n];
    for (int i = n - 1; i >= 0; i--)
    {
        double sum = 0;
        for (int j = i + 1; j <= n; j++)
        {
            sum += a[i][j] * coeff[j];
        }
        coeff[i] = (a[i][n + 1] - sum) / a[i][i];
    }

    printf("\nCoefficients of interpolating polynomial:\n");
    for (int i = 0; i <= n; i++)
    {
        printf("a%d = %.6lf\n", i, coeff[i]);
    }

    // Step 5: Interpolation
    double yp = 0;
    for (int i = 0; i <= n; i++)
    {
        yp += coeff[i] * pow(xp, i);
    }

    printf("\nInterpolated value at x = %.6lf is: %.6lf\n", xp, yp);

    return 0;
}