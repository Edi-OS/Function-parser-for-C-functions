#include <stdio.h>
#include <string.h>
#include <stdbool.h>



void sayHello(); // ceau coaie
static void printNumber(int n);
static const int square(int x);

// 1. Funcție fără parametri, fără return
void sayHello() { // ceau coaie
    printf("Hello, World!\n");
}

// 2. Funcție cu un parametru int, return void
static void printNumber(int n) {
    printf("Number: %d\n", n);
}

// 3. Funcție cu return int
static const int square(int x) {
    return x * x;
}

// 4. Funcție cu doi parametri și return float
float average(int a, int b) {
    return (a + b) / 2.0f;
}

// 5. Funcție care întoarce un char
char getFirstChar(const char *text) {
    return text[0];
}

// 6. Funcție recursivă pentru factorial
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

// 7. Funcție cu parametru pointer
void increment(int *x) {
    (*x)++;
}

// 8. Funcție booleană
bool isEven(int n) {
    return n % 2 == 0;
}

// 9. Funcție care folosește array
int sumArray(int arr[], int len) {
    int sum = 0;
    for (int i = 0; i < len; i++) sum += arr[i];
    return sum;
}

// 10. Funcție care întoarce un string (const char*)
const char* greet(const char *name) {
    static char buffer[50];
    snprintf(buffer, sizeof(buffer), "Hello, %s!", name);
    return buffer;
}

int main() {
    sayHello();
    printNumber(42);
    printf("Square of 5: %d\n", square(5));
    printf("Average of 4 and 8: %.2f\n", average(4, 8));
    printf("First char of 'Parser': %c\n", getFirstChar("Parser"));
    printf("Factorial of 5: %d\n", factorial(5));

    int val = 10;
    increment(&val);
    printf("Incremented value: %d\n", val);

    printf("Is 10 even? %s\n", isEven(10) ? "Yes" : "No");

    int arr[] = {1, 2, 3, 4, 5};
    printf("Sum of array: %d\n", sumArray(arr, 5));

    printf("%s\n", greet("Eduard"));

    return 0;
}