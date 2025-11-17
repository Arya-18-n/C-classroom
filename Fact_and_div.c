#include <stdio.h>

void finddiv(int n) {
    printf("Divisors of %d are: ", n);
    for (int i = 1; i <= n; i++) {
        if (n % i == 0) {
            printf("%d ", i);
        }
    }
}

void fact(int n) {
    int factorial = 1;
    for (int i = 1; i <= n; i++) {
        factorial = factorial * i;
    }
    printf("Factorial of %d is %d\n", n, factorial);
}

int main() {
    int choose, n;

    printf("Enter a Number: ");
    scanf("%d", &n);

    printf("Find factorial [1]\n");
    printf("Find divisors [2]\n");
    printf("Choose 1 or 2: ");
    scanf("%d", &choose);

    if (choose == 1) {
        fact(n);
    } else{
        finddiv(n);
    } 
    return 0;
}