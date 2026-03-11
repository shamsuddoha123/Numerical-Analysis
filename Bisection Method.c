#include <stdio.h>
#include <math.h>

// Function definition: f(x) = 3x - cos(x) - 1
double f(double x)
{
    return 3 * x - cos(x) - 1;
}

// Bisection Method
void bisection(double xl, double xu, int maxIterations, double stopError, int useError)
{
    double xOld = 0, xNew = 0, error = 100;

    printf("Iter\t\txl\t\txu\t\tx\t\tError(%%)\n");

    for (int i = 1; i <= maxIterations; ++i)
    {
        xNew = (xl + xu) / 2.0;

        printf("%d\t\t%.6lf\t%.6lf\t%.6lf", i, xl, xu, xNew);

        if (i > 1)
        {
            error = fabs((xNew - xOld) / xNew) * 100;
            printf("\t%.6lf\n", error);

            if (useError && error < stopError)
                break;
        }
        else
        {
            printf("\t-\n");
        }

        if (f(xNew) == 0.0)
            break;
        else if (f(xl) * f(xNew) < 0)
            xu = xNew;
        else
            xl = xNew;

        xOld = xNew;
    }

    printf("\nApproximate root: %.6lf\n", xNew);
}

int main()
{
    double xl, xu;
    int choice;

    // Input validation loop
    while (1)
    {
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

    if (choice == 1)
    {
        int n;
        printf("Enter number of iterations: ");
        scanf("%d", &n);
        bisection(xl, xu, n, 0.0, 0);
    }
    else if (choice == 2)
    {
        double approxError;
        printf("Enter maximum approximate error (e.g., 0.01): ");
        scanf("%lf", &approxError);
        bisection(xl, xu, 1000, approxError, 1); // Max 1000 iterations
    }
    else
    {
        printf("Invalid choice! Please enter 1 or 2.\n");
    }

    return 0;
}