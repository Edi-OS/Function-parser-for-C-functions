#include <stdio.h>
#include <stdbool.h>

// ====================== Prototipuri ======================
void sayHello(void);
int* findMax(int* arr, int len);
const char* greet(const char* name);
static void printNumber(int n);
float average(int a, int b);

// ====================== Definiții ======================

// simplu
void sayHello(void) {
    printf("Hello, world!\n");
}

// funcție cu pointer ca parametru și return pointer
int* findMax(int* arr, int len) {
    if (len == 0) return NULL;
    int* max = &arr[0];
    for (int i = 1; i < len; i++) {
        if (arr[i] > *max) {
            max = &arr[i];
        }
    }
    return max;
}

// const + pointer
const char* greet(const char* name) {
    return name ? name : "stranger";
}

// static
static void printNumber(int n) {
    printf("Number: %d\n", n);
}

// funcție cu return float
float average(int a, int b) {
    return (a + b) / 2.0f;
}

// funcție cu parametru pointer la pointer
void increment(int *x) {
    if (x) (*x)++;
}

// funcție booleană
bool isEven(int n) {
    return n % 2 == 0;
}

// main
int main(void) {
    int arr[5] = {1, 5, 2, 9, 3};
    int* maxVal = findMax(arr, 5);
    printf("Max = %d\n", *maxVal);

    sayHello();
    printNumber(42);

    printf("Even? %d\n", isEven(10));
    printf("Greet: %s\n", greet("Eduard"));

    return 0;
}
