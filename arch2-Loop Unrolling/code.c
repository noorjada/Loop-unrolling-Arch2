#include <immintrin.h>  // Portable to all x86 compilers
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define _CRT_SECURE_NO_WARNINGS
#define _GNU_SOURCE

#define DATA float
#include <chrono>

double seconds()
{
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

// Function to get the current time

// Function to initialize the array with random values
void initialize_array(DATA a[], int size)
{
    for (int i = 0; i < size; i++)
    {
        a[i] = rand() % 2;  // Random values 0 or 1
    }
}

// Normal loop version
void normal(DATA a[], int size)
{
    for (int i = 0; i < size; i++)
    {
        a[i] = a[i] + 5;
    }
}

// Unrolled loop (Degree = 4)
void unrolled_4(DATA a[], int size)
{
    int i;
    for (i = 0; i <= size - 4; i += 4)
    {
        a[i] = a[i] + 5;
        a[i + 1] = a[i + 1] + 5;
        a[i + 2] = a[i + 2] + 5;
        a[i + 3] = a[i + 3] + 5;
    }
    for (; i < size; i++) // Handle remainder
    {
        a[i] = a[i] + 5;
    }
}

// Unrolled loop (Degree = 8)
void unrolled_8(DATA a[], int size)
{
    int i;
    for (i = 0; i <= size - 8; i += 8)
    {
        a[i] = a[i] + 5;
        a[i + 1] = a[i + 1] + 5;
        a[i + 2] = a[i + 2] + 5;
        a[i + 3] = a[i + 3] + 5;
        a[i + 4] = a[i + 4] + 5;
        a[i + 5] = a[i + 5] + 5;
        a[i + 6] = a[i + 6] + 5;
        a[i + 7] = a[i + 7] + 5;
    }
    for (; i < size; i++)
    {
        a[i] = a[i] + 5;
    }
}

// Unrolled loop (Degree = 16)
void unrolled_16(DATA a[], int size)
{
    int i;
    for (i = 0; i <= size - 16; i += 16)
    {
        for (int j = 0; j < 16; j++) {
            a[i + j] = a[i + j] + 5;
        }
    }
    for (; i < size; i++)
    {
        a[i] = a[i] + 5;
    }
}

// Unrolled loop (Degree = 64)
void unrolled_64(DATA a[], int size)
{
    int i;
    for (i = 0; i <= size - 64; i += 64)
    {
        for (int j = 0; j < 64; j++) {
            a[i + j] = a[i + j] + 5;
        }
    }
    for (; i < size; i++)
    {
        a[i] = a[i] + 5;
    }
}

// Function to test performance
void test_performance(int size)
{
    DATA* A = (DATA*)malloc(size * sizeof(DATA));
    initialize_array(A, size);

    double before, after, normal_time, unrolled4_time, unrolled8_time, unrolled16_time, unrolled64_time;

    // Normal Loop
    before = seconds();
    normal(A, size);
    after = seconds();
    normal_time = after - before;
    printf("Normal Time (size %d): %f sec\n", size, normal_time);

    // Unrolled 4
    initialize_array(A, size);
    before = seconds();
    unrolled_4(A, size);
    after = seconds();
    unrolled4_time = after - before;
    printf("Unrolled-4 Time: %f sec (Speedup: %f)\n", unrolled4_time, normal_time / unrolled4_time);

    // Unrolled 8
    initialize_array(A, size);
    before = seconds();
    unrolled_8(A, size);
    after = seconds();
    unrolled8_time = after - before;
    printf("Unrolled-8 Time: %f sec (Speedup: %f)\n", unrolled8_time, normal_time / unrolled8_time);

    // Unrolled 16
    initialize_array(A, size);
    before = seconds();
    unrolled_16(A, size);
    after = seconds();
    unrolled16_time = after - before;
    printf("Unrolled-16 Time: %f sec (Speedup: %f)\n", unrolled16_time, normal_time / unrolled16_time);

    // Unrolled 64
    initialize_array(A, size);
    before = seconds();
    unrolled_64(A, size);
    after = seconds();
    unrolled64_time = after - before;
    printf("Unrolled-64 Time: %f sec (Speedup: %f)\n", unrolled64_time, normal_time / unrolled64_time);

    free(A);
}

int main()
{
    // Run tests for different sizes
    test_performance(1024);
    test_performance(1024 * 1024);
    test_performance(16 * 1024 * 1024);

    return 0;
}
