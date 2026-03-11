#include <stdio.h>
#include <math.h>

// Function f(x) = 3x - cos(x) - 1
double f(double x) {
    return 3 * x - cos(x) - 1;
}

// False Position Method
void falsePosition(double xl, double xu, int maxIterations, double stopError, int useError) {
    double xr = xl, xr_old, fxr, error = 100;

    printf("Iter\t\txl\t\txu\t\txr\t\tf(xr)\t\tError(%%)\n");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 1; i <= maxIterations; ++i) {
        xr_old = xr;
        xr = (xl * f(xu) - xu * f(xl)) / (f(xu) - f(xl));
        fxr = f(xr);

        if (i > 1) {
            error = fabs((xr - xr_old) / xr) * 100;
        }

        printf("%d\t\t%.6lf\t%.6lf\t%.6lf\t%.6lf\t", i, xl, xu, xr, fxr);

        if (i == 1)
            printf("-\n");
        else
            printf("%.6lf\n", error);

        if (fxr == 0.0)
            break;
        else if (f(xl) * fxr < 0)
            xu = xr;
        else
            xl = xr;

        if (useError && i > 1 && error < stopError)
            break;
    }

    printf("\nApproximate Root: %.6lf\n", xr);
}

int main() {
    double xl, xu;
    int choice;

    // Validate interval
    while (1) {
        printf("Enter lower bound (xl): ");
        scanf("%lf", &xl);
        printf("Enter upper bound (xu): ");
        scanf("%lf", &xu);

        if (f(xl) * f(xu) < 0)
            break;
        else
            printf("Invalid interval! f(xl) and f(xu) must have opposite signs.\n\n");
    }

    printf("\nChoose an option:\n");
    printf("1. Fixed number of iterations\n");
    printf("2. Stop when Approximate Error is small enough\n");
    printf("Enter your choice (1 or 2): ");
    scanf("%d", &choice);

    if (choice == 1) {
        int iterations;
        printf("Enter number of iterations: ");
        scanf("%d", &iterations);
        falsePosition(xl, xu, iterations, 0.0, 0);
    } else if (choice == 2) {
        double stopError;
        printf("Enter maximum approximate error (in %): ");
        scanf("%lf", &stopError);
        falsePosition(xl, xu, 1000, stopError, 1);  // Max 1000 iterations
    } else {
        printf("Invalid choice! Please enter 1 or 2.\n");
    }

    return 0;
}