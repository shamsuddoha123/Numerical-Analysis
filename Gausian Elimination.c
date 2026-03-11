#include <stdio.h>

int main()
{
    float a[10][11], x[10];
    int n, i, j, k, r, c;
    float factor, sum;

    printf("Enter number of variables: ");
    scanf("%d", &n);

    printf("Enter the coefficients of the augmented matrix (row by row):\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j <= n; j++)
        {
            scanf("%f", &a[i][j]);
        }
    }

    printf("\nInitial Matrix:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j <= n; j++)
        {
            printf("%10.4f ", a[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    // Forward Elimination
    for (k = 0; k < n - 1; k++)
    {
        if (a[k][k] == 0.0)
        {
            printf("Zero pivot found. Naive Gaussian elimination fails.\n");
            return -1;
        }

        for (i = k + 1; i < n; i++)
        {
            factor = a[i][k] / a[k][k];
            for (j = k; j <= n; j++)
            {
                a[i][j] = a[i][j] - factor * a[k][j];
            }

            printf("After eliminating row %d using row %d:\n", i + 1, k + 1);
            for (r = 0; r < n; r++)
            {
                for (c = 0; c <= n; c++)
                {
                    printf("%10.4f ", a[r][c]);
                }
                printf("\n");
            }
            printf("\n");
        }
    }

    // Back Substitution
    x[n - 1] = a[n - 1][n] / a[n - 1][n - 1];
    for (i = n - 2; i >= 0; i--)
    {
        sum = 0;
        for (j = i + 1; j < n; j++)
        {
            sum += a[i][j] * x[j];
        }
        x[i] = (a[i][n] - sum) / a[i][i];
    }

    // Display solution
    printf("Solution:\n");
    for (i = 0; i < n; i++)
    {
        printf("x%d=%.6f\n", i + 1, x[i]);
    }

    return 0;
}