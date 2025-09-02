#include <stdio.h>
#include <math.h>

#define M_PI 3.14159265358979323846

int calc(int mode){
    int choice, x, y, n;
    float a, b;
    printf("%s\n", "=======Welcome to Badr's calculator!=======");
    printf("%s\n", "===========================================");
    printf("===============Mode: %s===============\n", (mode == 0) ? "RADIANS" : "DEGREES");
    printf("%s\n", "Please select a number to begin");
    printf("%s\n", "===========================================");
    puts("1/ Addition");
    puts("2/ Substraction");
    puts("3/ Multiplication");
    puts("4/ Division");
    puts("5/ Modulo(only integers)");
    puts("6/ Power");
    puts("7/ Natural logarithm(ln)");
    puts("8/ Logarithm(log_a)");
    puts("9/ Sine");
    puts("10/ Cosine");
    puts("11/ Tangent");
    puts("12/ Roots");
    puts("13/ Change mode");
    puts("0/ Exit");
    printf("%s\n", "===========================================");
    printf("Please enter your choice:\t");
    scanf("%d", &choice);
    switch (choice){
        case 1:
        printf("a =\t");
        scanf("%f", &a);
        printf("b =\t");
        scanf("%f", &b);
        printf("a + b =\t %f", a+b);
        break;
        case 2:
        printf("a =\t");
        scanf("%f", &a);
        printf("b =\t");
        scanf("%f", &b);
        printf("a - b =\t %f", a-b);
        break;
        case 3:
        printf("a =\t");
        scanf("%f", &a);
        printf("b =\t");
        scanf("%f", &b);
        printf("a x b =\t %f", a*b);
        break;
        case 4:
        printf("a =\t");
        scanf("%f", &a);
        printf("b =\t");
        scanf("%f", &b);
        if (b != 0){
            printf("a / b =\t %f", a/b);
        }else{
            puts("Division impossible by zero!");
        }
        break;
        case 5:
        printf("x =\t");
        scanf("%d", &x);
        printf("y =\t");
        scanf("%d", &y);
        printf("x mod y =\t %d", x%y);
        break;
        case 6:
        printf("a =\t");
        scanf("%f", &a);
        printf("b =\t");
        scanf("%f", &b);
        printf("a^b =\t %f", pow(a, b));
        break;
        case 7:
        printf("a =\t");
        scanf("%f", &a);
        printf("ln(a) =\t %f", log(a));
        break;
        case 8:
        printf("a =\t");
        scanf("%f", &a);
        printf("b =\t");
        scanf("%f", &b);
        if (log(b) != 0){
            printf("log_b (a) =\t %f", log(a)/log(b));
        }else{
            puts("Division impossible by zero!(ln(b) = 0)");
        }
        break;
        case 9:
        printf("a =\t");
        scanf("%f", &a);
        if (mode == 0){
            printf("sin(a) =\t %f", sin(a));
        }else if (mode == 1){
            printf("sin(a) =\t %f", sin((a*M_PI)/180));
        }
        break;
        case 10:
        printf("a =\t");
        scanf("%f", &a);
        if (mode == 0){
            printf("cos(a) =\t %f", cos(a));
        }else if (mode == 1){
            printf("cos(a) =\t %f", cos((a*M_PI)/180));
        }
        break;
        case 11:
        printf("a =\t");
        scanf("%f", &a);
        if (mode == 0 && cos(a) != 0){
            printf("tan(a) =\t %f", tan(a));
        }else if (mode == 1 && cos((a*M_PI)/180) != 0){
            printf("tan(a) =\t %f", tan((a*M_PI)/180));
        }else{
            puts("Division impossible by zero!(cos(a) = 0)");
        }
        break;
        case 12:
        printf("a =\t");
        scanf("%f", &a);
        printf("n =\t");
        scanf("%d", &n);
        if (n != 0){
            printf("%d-th root of a =\t %f", n, exp(log(a)/n));
        }else{
            puts("Division impossible by zero!(n = 0)");
        }
        break;
        case 13:
        if (mode == 0){
            calc(1);
        }else if (mode == 1){
            calc(0);
        }
        printf("mode: %d\n", mode);
        break;
        case 0:
        return 0;
        break;
        default:
        printf("Please enter the valid number\n");
        calc(mode);
    }
    printf("\n");
    calc(mode);
    return 0;
}



int main(){
    int mode = 0; //Radians 0 ; Degree 1
    calc(mode);
}