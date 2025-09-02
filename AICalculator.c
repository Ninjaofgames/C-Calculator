// scientific_calculator.c
// Build:  gcc -std=c99 -O2 -lm -o sci_calc scientific_calculator.c
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <limits.h>

typedef enum { RAD = 0, DEG = 1 } AngleMode;

static AngleMode angle_mode = RAD;

static double to_radians(double x) {
    return (angle_mode == DEG) ? (x * M_PI / 180.0) : x;
}

static void print_header(void) {
    printf("\n================= SCIENTIFIC CALCULATOR =================\n");
    printf("Angle mode: %s\n", angle_mode == RAD ? "Radians" : "Degrees");
    printf("---------------------------------------------------------\n");
}

static void menu(void) {
    printf("\nSelect an operation:\n");
    printf(" 1) Addition (a + b)\n");
    printf(" 2) Subtraction (a - b)\n");
    printf(" 3) Multiplication (a * b)\n");
    printf(" 4) Division (a / b)\n");
    printf(" 5) Modulo (a %% b) [integers]\n");
    printf(" 6) Power (a ^ b)\n");
    printf(" 7) Natural log ln(x)\n");
    printf(" 8) Log base 10 log10(x)\n");
    printf(" 9) Log base b of x (log_b x)\n");
    printf("10) Sine   sin(x)\n");
    printf("11) Cosine cos(x)\n");
    printf("12) Tangent tan(x)\n");
    printf("13) Square root sqrt(x)\n");
    printf("14) Cube root   cbrt(x)\n");
    printf("15) n-th root (root_n(x))\n");
    printf("16) Toggle angle mode (Radians/Degrees)\n");
    printf(" 0) Exit\n");
    printf("---------------------------------------------------------\n");
    printf("Enter choice: ");
}

static void clear_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { /* discard */ }
}

static bool read_double(const char* prompt, double* out) {
    printf("%s", prompt);
    if (scanf("%lf", out) != 1) { clear_stdin(); return false; }
    return true;
}

static bool read_int(const char* prompt, int* out) {
    printf("%s", prompt);
    if (scanf("%d", out) != 1) { clear_stdin(); return false; }
    return true;
}

int main(void) {
    int choice;

    printf("Tip: Trig functions use %s (toggle via option 16).\n",
           angle_mode == RAD ? "radians" : "degrees");

    while (1) {
        print_header();
        menu();

        if (scanf("%d", &choice) != 1) { clear_stdin(); continue; }

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }

        double a, b, x, base;
        int ia, ib, n;

        switch (choice) {
            case 1: // +
                if (!read_double("a = ", &a) || !read_double("b = ", &b)) { puts("Invalid input."); break; }
                printf("Result: %.15g\n", a + b);
                break;

            case 2: // -
                if (!read_double("a = ", &a) || !read_double("b = ", &b)) { puts("Invalid input."); break; }
                printf("Result: %.15g\n", a - b);
                break;

            case 3: // *
                if (!read_double("a = ", &a) || !read_double("b = ", &b)) { puts("Invalid input."); break; }
                printf("Result: %.15g\n", a * b);
                break;

            case 4: // /
                if (!read_double("a = ", &a) || !read_double("b = ", &b)) { puts("Invalid input."); break; }
                if (b == 0.0) { puts("Error: division by zero."); break; }
                printf("Result: %.15g\n", a / b);
                break;

            case 5: // modulo (integers)
                if (!read_int("a (int) = ", &ia) || !read_int("b (int) = ", &ib)) { puts("Invalid input."); break; }
                if (ib == 0) { puts("Error: modulo by zero."); break; }
                printf("Result: %d\n", ia % ib);
                break;

            case 6: // power
                if (!read_double("a (base) = ", &a) || !read_double("b (exponent) = ", &b)) { puts("Invalid input."); break; }
                // Some domains like 0^0 or negative base with non-integer exponent produce NaN per IEEE.
                printf("Result: %.15g\n", pow(a, b));
                break;

            case 7: // ln
                if (!read_double("x = ", &x)) { puts("Invalid input."); break; }
                if (x <= 0.0) { puts("Domain error: ln(x) requires x > 0."); break; }
                printf("Result: %.15g\n", log(x));
                break;

            case 8: // log10
                if (!read_double("x = ", &x)) { puts("Invalid input."); break; }
                if (x <= 0.0) { puts("Domain error: log10(x) requires x > 0."); break; }
                printf("Result: %.15g\n", log10(x));
                break;

            case 9: // log base b of x
                if (!read_double("x = ", &x) || !read_double("base b = ", &base)) { puts("Invalid input."); break; }
                if (x <= 0.0 || base <= 0.0 || base == 1.0) {
                    puts("Domain error: require x > 0, b > 0, b != 1.");
                    break;
                }
                printf("Result: %.15g\n", log(x) / log(base));
                break;

            case 10: // sin
                if (!read_double("x = ", &x)) { puts("Invalid input."); break; }
                printf("Result: %.15g\n", sin(to_radians(x)));
                break;

            case 11: // cos
                if (!read_double("x = ", &x)) { puts("Invalid input."); break; }
                printf("Result: %.15g\n", cos(to_radians(x)));
                break;

            case 12: // tan
                if (!read_double("x = ", &x)) { puts("Invalid input."); break; }
                // Note: tan undefined when cos == 0; math library will produce large values/inf near asymptotes.
                printf("Result: %.15g\n", tan(to_radians(x)));
                break;

            case 13: // sqrt
                if (!read_double("x = ", &x)) { puts("Invalid input."); break; }
                if (x < 0.0) { puts("Domain error: sqrt(x) requires x >= 0."); break; }
                printf("Result: %.15g\n", sqrt(x));
                break;

            case 14: // cbrt
                if (!read_double("x = ", &x)) { puts("Invalid input."); break; }
                printf("Result: %.15g\n", cbrt(x));
                break;

            case 15: // n-th root
                if (!read_double("x = ", &x) || !read_int("n (integer, != 0) = ", &n)) { puts("Invalid input."); break; }
                if (n == 0) { puts("Error: n must not be zero."); break; }
                if (x < 0 && (n % 2 == 0)) { puts("Domain error: even root of negative number is not real."); break; }
                if (x < 0 && (n % 2 != 0)) {
                    // odd root of negative: - (|x|)^(1/n)
                    double res = -pow(fabs(x), 1.0 / (double)n);
                    printf("Result: %.15g\n", res);
                } else {
                    printf("Result: %.15g\n", pow(x, 1.0 / (double)n));
                }
                break;

            case 16: // toggle angle mode
                angle_mode = (angle_mode == RAD) ? DEG : RAD;
                printf("Angle mode switched to %s.\n", angle_mode == RAD ? "Radians" : "Degrees");
                break;

            default:
                puts("Unknown option. Please choose a valid number from the menu.");
                break;
        }
    }

    return 0;
}
