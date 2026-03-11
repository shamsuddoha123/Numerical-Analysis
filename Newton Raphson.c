#include <stdio.h>
#include <math.h>

// Function f(x) = 3x - cos(x) - 1
double f(double x) {
    return 3 * x - cos(x) - 1;
}

// Derivative f'(x) = 3 + sin(x)
double f_prime(double x) {
    return 3 + sin(x);
}

// Newton-Raphson Method
void Newton_Raphson(double Xo, int max_iterations, double stopErrorPercent, int useError) {
    double Xr_old = Xo, Xr_new, approx_error = 100.0;

    printf("Step\t\tXi\t\t\tApprox. Error (%%)\n");

    for (int step = 1; step <= max_iterations; step++) {
        if (f_prime(Xr_old) == 0) {
            printf("Derivative is zero. Cannot proceed (division by zero).\n");
            return;
        }

        Xr_new = Xr_old - f(Xr_old) / f_prime(Xr_old);

        printf("%d\t\t%.6lf\t\t", step, Xr_new);

        if (step == 1) {
            printf("-\n");
        } else {
            approx_error = fabs((Xr_new - Xr_old) / Xr_new) * 100;
            printf("%.6lf\n", approx_error);

            if (useError && approx_error < stopErrorPercent) {
                break;
            }
        }

        Xr_old = Xr_new;
    }

    printf("\nThe estimated root is: %.6lf\n", Xr_new);
}

int main() {
    double Xo;
    int choice;

    printf("Enter initial guess Xo: ");
    scanf("%lf", &Xo);

    printf("\nChoose an option:\n");
    printf("1. Fixed number of iterations\n");
    printf("2. Stop when Approximate Error is small enough\n");
    printf("Enter your choice (1 or 2): ");
    scanf("%d", &choice);

    if (choice == 1) {
        int iterations;
        printf("Enter number of iterations: ");
        scanf("%d", &iterations);
        Newton_Raphson(Xo, iterations, 0.0, 0);
    } else if (choice == 2) {
        double errorTolerance;
        printf("Enter maximum approximate error (in %%, e.g., 0.01): ");
        scanf("%lf", &errorTolerance);
        Newton_Raphson(Xo, 1000, errorTolerance, 1);  // Max 1000 iterations
    } else {
        printf("Invalid choice! Please enter 1 or 2.\n");
    }

    return 0;
}