#include <stdio.h>
#include <math.h>

int sumGeometricSeries(double a, double r, int n) {
    if (r == 1) {
       return a * n; // for r = 1 Sn = a*n.
    } else {
       return (a * (1 - pow(r, n)) / (1 - r)); 
    }
}

int main() {
    double a, r;
    int n;

    
    printf("Enter the first term [a]: ");
    scanf("%lf", &a);

    printf("Enter the common ratio [r]: ");
    scanf("%lf", &r);

    printf("Enter the number of terms [n]: ");
    scanf("%d", &n);


    int sum = sumGeometricSeries(a, r, n);


    printf("The sum of the geometric series is: %d", sum);

    return 0;
}