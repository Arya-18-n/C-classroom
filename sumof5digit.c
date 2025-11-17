#include <stdio.h>

int main() {
    int num, sum = 0, reverse = 0, temp, digit;

   
    printf("Enter a 5-digit number: ");
    scanf("%d", &num);

  
    temp = num;

    while (temp > 0) {
        digit = temp % 10;  
        sum += digit;    
        reverse = reverse * 10 + digit; 
        temp /= 10;     
    }

  
    printf("Sum of digits: %d\n", sum);
    printf("Reverse of number: %d\n", reverse);

    return 0;
}
