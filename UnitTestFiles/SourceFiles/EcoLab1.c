/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   EcoLab1 Tests
 * </сводка>
 *
 * <описание>
 *   Тесты для компонента EcoLab1 - корректность и производительность
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include <time.h>
#include <stdlib.h>
#include <stdio.h>

/* Eco OS */
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoInterfaceBus1.h"
#include "IdEcoFileSystemManagement1.h"
#include "IEcoLab1Events.h"
#include "IdEcoLab1.h"
#include "IdEcoList1.h"
#include "CEcoLab1Sink.h"
#include "IEcoConnectionPointContainer.h"

#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
#include "IdEcoCalculatorA.h"
#include "IdEcoCalculatorB.h"
#include "IdEcoCalculatorD.h"
#include "IdEcoCalculatorE.h"


/* ==================== ПРОВЕРКА ОБРАТНЫХ ВЫЗОВОВ ==================== */

/*
 *
 * <сводка>
 *   Функция проверки работы всех алгоритмов сортировки
 * </сводка>
 *
 */
void test_callbacks(IEcoLab1* pIEcoLab1) {
    int16_t result;
    
    printf("\n=== Callbacks Tests - All Data Types ===\n");

	/* Test 1: cocktailSortInt */
	printf("\n--- Testing cocktailSortInt ---\n");
	{
		int arr[] = {2, 5, 1, 0, -3, 8, 2};
		uint32_t n = 7, i = 0;
    
		printf("Input:    [2, 5, 1, 0, -3, 8, 2]\n");
		result = pIEcoLab1->pVTbl->cocktailSortInt(pIEcoLab1, arr, n);
    
		if (result == 0) {
			printf("Result:   [");
			for (i = 0; i < n; i++) {
				printf("%d%s", arr[i], (i < n-1) ? ", " : "");
			}
			printf("]\n");
		} else {
			printf("Error: %d\n", result);
		}
	}

	/* Test 2: cocktailSortLong */
	printf("\n--- Testing cocktailSortLong ---\n");
	{
		int64_t arr[] = {20000, 50000, -10012, 0, -3653, 89753, 203};
		uint32_t n = 7, i = 0;
    
		printf("Input:    [20000, 50000, -10012, 0, -3653, 89753, 203]\n");
		result = pIEcoLab1->pVTbl->cocktailSortLong(pIEcoLab1, arr, n);
    
		if (result == 0) {
			printf("Result:   [");
			for (i = 0; i < n; i++) {
				printf("%lld%s", arr[i], (i < n-1) ? ", " : "");
			}
			printf("]\n");
		} else {
			printf("Error: %d\n", result);
		}
	}

	/* Test 3: cocktailSortFloat */
	printf("\n--- Testing cocktailSortFloat ---\n");
	{
		float arr[] = {1.2f, -0.05f, -8.2f, 9.3f, 5.4f, 0.5f, 9.32f};
		uint32_t n = 7, i = 0;
    
		printf("Input:    [1.20, -0.05, -8.20, 9.30, 5.40, 0.50, 9.32]\n");
		result = pIEcoLab1->pVTbl->cocktailSortFloat(pIEcoLab1, arr, n);
    
		if (result == 0) {
			printf("Result:   [");
			for (i = 0; i < n; i++) {
				printf("%.2f%s", arr[i], (i < n-1) ? ", " : "");
			}
			printf("]\n");
		} else {
			printf("Error: %d\n", result);
		}
	}

	/* Test 4: cocktailSortDouble */
	printf("\n--- Testing cocktailSortDouble ---\n");
	{
		double arr[] = {123.45, 45.678, -976.34, -5.45, 3456.34, -4665.24, 4956.73};
		uint32_t n = 7, i = 0;
    
		printf("Input:    [123.45, 45.68, -976.34, -5.45, 3456.34, -4665.24, 4956.73]\n");
		result = pIEcoLab1->pVTbl->cocktailSortDouble(pIEcoLab1, arr, n);
    
		if (result == 0) {
			printf("Result:   [");
			for (i = 0; i < n; i++) {
				printf("%.2f%s", arr[i], (i < n-1) ? ", " : "");
			}
			printf("]\n");
		} else {
			printf("Error: %d\n", result);
		}
	}

	/* Test 5: cocktailSortLongDouble */
	printf("\n--- Testing cocktailSortLongDouble ---\n");
	{
		long double arr[] = {1234567.89L, 90876543.21L, 23456788.98L, -98657452.34L, -45678567.64L, 28377565.86L, 789654.34L};
		uint32_t n = 7, i = 0;
    
		printf("Input:    [1234567.89, 90876543.21, 23456788.98, -98657452.34, -45678567.64, 28377565.86, 789654.34]\n");
		result = pIEcoLab1->pVTbl->cocktailSortLongDouble(pIEcoLab1, arr, n);
    
		if (result == 0) {
			printf("Result:   [");
			for (i = 0; i < n; i++) {
				printf("%.2Lf%s", arr[i], (i < n-1) ? ", " : "");
			}
			printf("]\n");
		} else {
			printf("Error: %d\n", result);
		}
	}
    
    printf("\n=== Callbacks Tests Completed ===\n");
}


/* ==================== ДОСТУПНОСТЬ И ФУНКЦИОНАЛЬНОСТЬ ИНТЕРФЕЙСОВ ==================== */

/*
 *
 * <сводка>
 *   Функция проверки доступности интерфейсов и их функциональности
 * </сводка>
 *
 */
void test_interface_operations(IEcoLab1* pIEcoLab1) {
    IEcoCalculatorX* pIX = 0;
    IEcoCalculatorY* pIY = 0;
    IEcoUnknown* pUnk = 0;
    IEcoUnknown* pUnk_from_IX = 0;
    IEcoUnknown* pUnk_from_IY = 0;
    IEcoCalculatorX* pIX_from_Y = 0;
    IEcoCalculatorY* pIY_from_X = 0;
    IEcoCalculatorX* pIX_from_Unk = 0;
    IEcoCalculatorY* pIY_from_Unk = 0;
    IEcoLab1* pLab1_from_X = 0;
    IEcoLab1* pLab1_from_Y = 0;
    IEcoLab1* pLab1_from_Unk = 0;
    int16_t result;

    printf("\n=== Interface Operations Test ===\n");

    /* === Математические операции и проверка доступности === */
    printf("\n--- Interface Availability & Operations ---\n");
    
    // IEcoCalculatorX
    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoCalculatorX, (void**)&pIX);
    if (result == 0 && pIX != 0) {
        printf("IEcoCalculatorX: AVAILABLE\n");
        printf("  Operations: 25 + 17 = %d, 42 - 19 = %d\n", 
               pIX->pVTbl->Addition(pIX, 25, 17),
               pIX->pVTbl->Subtraction(pIX, 42, 19));
    } else {
        printf("IEcoCalculatorX: NOT AVAILABLE\n");
    }

    // IEcoCalculatorY
    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoCalculatorY, (void**)&pIY);
    if (result == 0 && pIY != 0) {
        printf("IEcoCalculatorY: AVAILABLE\n");
        printf("  Operations: 8 * 7 = %d, 64 / 8 = %d\n",
               pIY->pVTbl->Multiplication(pIY, 8, 7),
               pIY->pVTbl->Division(pIY, 64, 8));
    } else {
        printf("IEcoCalculatorY: NOT AVAILABLE\n");
    }

    // IEcoUnknown
    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoUnknown, (void**)&pUnk);
    printf("IEcoUnknown: %s\n", (result == 0 && pUnk != 0) ? "AVAILABLE" : "NOT AVAILABLE");

    /* === Кросс-интерфейсные запросы === */
    printf("\n--- Cross-Interface Queries ---\n");

    // Получаем все основные интерфейсы если они доступны
    if (pIX != 0 && pIY != 0 && pUnk != 0) {
        // Запросы из IEcoCalculatorX
        printf("From IEcoCalculatorX:\n");
        result = pIX->pVTbl->QueryInterface(pIX, &IID_IEcoCalculatorY, (void**)&pIY_from_X);
        printf("  IEcoCalculatorY: %s\n", (result == 0 && pIY_from_X != 0) ? "OK" : "FAIL");
        
        result = pIX->pVTbl->QueryInterface(pIX, &IID_IEcoLab1, (void**)&pLab1_from_X);
        printf("  IEcoLab1: %s\n", (result == 0 && pLab1_from_X != 0) ? "OK" : "FAIL");

        result = pIX->pVTbl->QueryInterface(pIX, &IID_IEcoUnknown, (void**)&pUnk_from_IX);
        printf("  IEcoUnknown: %s\n", (result == 0 && pUnk_from_IX != 0) ? "OK" : "FAIL");

        // Запросы из IEcoCalculatorY
        printf("From IEcoCalculatorY:\n");
        result = pIY->pVTbl->QueryInterface(pIY, &IID_IEcoCalculatorX, (void**)&pIX_from_Y);
        printf("  IEcoCalculatorX: %s\n", (result == 0 && pIX_from_Y != 0) ? "OK" : "FAIL");
        
        result = pIY->pVTbl->QueryInterface(pIY, &IID_IEcoLab1, (void**)&pLab1_from_Y);
        printf("  IEcoLab1: %s\n", (result == 0 && pLab1_from_Y != 0) ? "OK" : "FAIL");

        result = pIY->pVTbl->QueryInterface(pIY, &IID_IEcoUnknown, (void**)&pUnk_from_IY);
        printf("  IEcoUnknown: %s\n", (result == 0 && pUnk_from_IY != 0) ? "OK" : "FAIL");

        // Запросы из IEcoUnknown
        printf("From IEcoUnknown:\n");
        result = pUnk->pVTbl->QueryInterface(pUnk, &IID_IEcoCalculatorX, (void**)&pIX_from_Unk);
        printf("  IEcoCalculatorX: %s\n", (result == 0 && pIX_from_Unk != 0) ? "OK" : "FAIL");
        
        result = pUnk->pVTbl->QueryInterface(pUnk, &IID_IEcoCalculatorY, (void**)&pIY_from_Unk);
        printf("  IEcoCalculatorY: %s\n", (result == 0 && pIY_from_Unk != 0) ? "OK" : "FAIL");
        
        result = pUnk->pVTbl->QueryInterface(pUnk, &IID_IEcoLab1, (void**)&pLab1_from_Unk);
        printf("  IEcoLab1: %s\n", (result == 0 && pLab1_from_Unk != 0) ? "OK" : "FAIL");
    } else {
        printf("Skipped - not all base interfaces available\n");
        printf("  Available: X=%s, Y=%s, Unk=%s\n",
            (pIX != 0) ? "YES" : "NO",
            (pIY != 0) ? "YES" : "NO", 
            (pUnk != 0) ? "YES" : "NO");
    }

    /* === Освобождение ресурсов === */
    if (pIX != 0) pIX->pVTbl->Release(pIX);
    if (pIY != 0) pIY->pVTbl->Release(pIY);
    if (pUnk != 0) pUnk->pVTbl->Release(pUnk);
    if (pUnk_from_IX != 0) pUnk_from_IX->pVTbl->Release(pUnk_from_IX);
    if (pUnk_from_IY != 0) pUnk_from_IY->pVTbl->Release(pUnk_from_IY);
    if (pIX_from_Y != 0) pIX_from_Y->pVTbl->Release(pIX_from_Y);
    if (pIY_from_X != 0) pIY_from_X->pVTbl->Release(pIY_from_X);
    if (pIX_from_Unk != 0) pIX_from_Unk->pVTbl->Release(pIX_from_Unk);
    if (pIY_from_Unk != 0) pIY_from_Unk->pVTbl->Release(pIY_from_Unk);
    if (pLab1_from_X != 0) pLab1_from_X->pVTbl->Release(pLab1_from_X);
    if (pLab1_from_Y != 0) pLab1_from_Y->pVTbl->Release(pLab1_from_Y);
    if (pLab1_from_Unk != 0) pLab1_from_Unk->pVTbl->Release(pLab1_from_Unk);

    printf("\n=== Interface Operations Test Complete ===\n\n");
}

/* ==================== УНИВЕРСАЛЬНЫЕ ФУНКЦИИ ==================== */

/* Тип для функции сравнения */
typedef int (__cdecl *compare_func_t)(const void*, const void*);

/*
 *
 * <сводка>
 *   Универсальная функция проверки корректности сортировки
 * </сводка>
 *
 */
int check_sorted(void* arr, uint32_t size, size_t elem_size, compare_func_t compare) {
    uint32_t i;
    char* byte_arr = (char*)arr;
    
    for (i = 0; i < size - 1; i++) {
        if (compare(byte_arr + i * elem_size, byte_arr + (i + 1) * elem_size) > 0) {
            return 0;
        }
    }
    return 1;
}

/*
 *
 * <сводка>
 *   Функции сравнения для разных типов
 * </сводка>
 *
 */
int __cdecl compare_int(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

int __cdecl compare_long(const void* a, const void* b) {
    int64_t diff = (*(int64_t*)a - *(int64_t*)b);
    return (diff > 0) ? 1 : ((diff < 0) ? -1 : 0);
}

int __cdecl compare_float(const void* a, const void* b) {
    float diff = (*(float*)a - *(float*)b);
    return (diff > 0) ? 1 : ((diff < 0) ? -1 : 0);
}

int __cdecl compare_double(const void* a, const void* b) {
    double diff = (*(double*)a - *(double*)b);
    return (diff > 0) ? 1 : ((diff < 0) ? -1 : 0);
}

int __cdecl compare_long_double(const void* a, const void* b) {
    long double diff = (*(long double*)a - *(long double*)b);
    return (diff > 0) ? 1 : ((diff < 0) ? -1 : 0);
}

/*
 *
 * <сводка>
 *   Функция генерации случайного массива int
 * </сводка>
 *
 */
int* generate_random_int_array(uint32_t size, int min, int max) {
    int* arr = (int*)malloc(size * sizeof(int));
    uint32_t i;
    if (arr) {
        for (i = 0; i < size; i++) {
            arr[i] = min + rand() % (max - min + 1);
        }
    }
    return arr;
}

/* ==================== ТЕСТЫ КОРРЕКТНОСТИ ==================== */

/*
 *
 * <сводка>
 *   Функция проверки работы всех алгоритмов сортировки
 * </сводка>
 *
 */
void test_correctness_all_types(IEcoLab1* pIEcoLab1) {
    int16_t result;
    
    printf("\n=== Correctness Tests - All Data Types ===\n");

	/* Test 1: cocktailSortInt */
	printf("\n--- Testing cocktailSortInt ---\n");
	{
		int arr[] = {2, 5, 1, 0, -3, 8, 2};
		uint32_t n = 7, i = 0;
    
		printf("Input:    [2, 5, 1, 0, -3, 8, 2]\n");
		result = pIEcoLab1->pVTbl->cocktailSortInt(pIEcoLab1, arr, n);
    
		if (result == 0) {
			printf("Result:   [");
			for (i = 0; i < n; i++) {
				printf("%d%s", arr[i], (i < n-1) ? ", " : "");
			}
			printf("]\n");
			printf("Status:   %s\n", check_sorted(arr, n, sizeof(int), compare_int) ? "PASSED" : "FAILED");
		} else {
			printf("Error: %d\n", result);
		}
	}

	/* Test 2: cocktailSortLong */
	printf("\n--- Testing cocktailSortLong ---\n");
	{
		int64_t arr[] = {20000, 50000, -10012, 0, -3653, 89753, 203};
		uint32_t n = 7, i = 0;
    
		printf("Input:    [20000, 50000, -10012, 0, -3653, 89753, 203]\n");
		result = pIEcoLab1->pVTbl->cocktailSortLong(pIEcoLab1, arr, n);
    
		if (result == 0) {
			printf("Result:   [");
			for (i = 0; i < n; i++) {
				printf("%lld%s", arr[i], (i < n-1) ? ", " : "");
			}
			printf("]\n");
			printf("Status:   %s\n", check_sorted(arr, n, sizeof(int64_t), compare_long) ? "PASSED" : "FAILED");
		} else {
			printf("Error: %d\n", result);
		}
	}

	/* Test 3: cocktailSortFloat */
	printf("\n--- Testing cocktailSortFloat ---\n");
	{
		float arr[] = {1.2f, -0.05f, -8.2f, 9.3f, 5.4f, 0.5f, 9.32f};
		uint32_t n = 7, i = 0;
    
		printf("Input:    [1.20, -0.05, -8.20, 9.30, 5.40, 0.50, 9.32]\n");
		result = pIEcoLab1->pVTbl->cocktailSortFloat(pIEcoLab1, arr, n);
    
		if (result == 0) {
			printf("Result:   [");
			for (i = 0; i < n; i++) {
				printf("%.2f%s", arr[i], (i < n-1) ? ", " : "");
			}
			printf("]\n");
			printf("Status:   %s\n", check_sorted(arr, n, sizeof(float), compare_float) ? "PASSED" : "FAILED");
		} else {
			printf("Error: %d\n", result);
		}
	}

	/* Test 4: cocktailSortDouble */
	printf("\n--- Testing cocktailSortDouble ---\n");
	{
		double arr[] = {123.45, 45.678, -976.34, -5.45, 3456.34, -4665.24, 4956.73};
		uint32_t n = 7, i = 0;
    
		printf("Input:    [123.45, 45.68, -976.34, -5.45, 3456.34, -4665.24, 4956.73]\n");
		result = pIEcoLab1->pVTbl->cocktailSortDouble(pIEcoLab1, arr, n);
    
		if (result == 0) {
			printf("Result:   [");
			for (i = 0; i < n; i++) {
				printf("%.2f%s", arr[i], (i < n-1) ? ", " : "");
			}
			printf("]\n");
			printf("Status:   %s\n", check_sorted(arr, n, sizeof(double), compare_double) ? "PASSED" : "FAILED");
		} else {
			printf("Error: %d\n", result);
		}
	}

	/* Test 5: cocktailSortLongDouble */
	printf("\n--- Testing cocktailSortLongDouble ---\n");
	{
		long double arr[] = {1234567.89L, 90876543.21L, 23456788.98L, -98657452.34L, -45678567.64L, 28377565.86L, 789654.34L};
		uint32_t n = 7, i = 0;
    
		printf("Input:    [1234567.89, 90876543.21, 23456788.98, -98657452.34, -45678567.64, 28377565.86, 789654.34]\n");
		result = pIEcoLab1->pVTbl->cocktailSortLongDouble(pIEcoLab1, arr, n);
    
		if (result == 0) {
			printf("Result:   [");
			for (i = 0; i < n; i++) {
				printf("%.2Lf%s", arr[i], (i < n-1) ? ", " : "");
			}
			printf("]\n");
			printf("Status:   %s\n", check_sorted(arr, n, sizeof(long double), compare_long_double) ? "PASSED" : "FAILED");
		} else {
			printf("Error: %d\n", result);
		}
	}
    
    printf("\n=== Correctness Tests Completed ===\n");
}

/* ==================== ТЕСТЫ ПРОИЗВОДИТЕЛЬНОСТИ ==================== */

/*
 *
 * <сводка>
 *   Функция сравнения производительности cocktailSort и qsort
 * </сводка>
 *
 */
void test_performance_comparison(IEcoLab1* pIEcoLab1) {
    uint32_t sizes[] = {100, 500, 1000, 5000, 10000, 25000, 50000};
    uint32_t numSizes = sizeof(sizes) / sizeof(sizes[0]);
    const uint32_t iterations = 20;
    uint32_t s, size, iter;
    double cocktail_time, qsort_time;
    clock_t start, end;
    
    srand((unsigned int)time(NULL));
    
    printf("\n=== Performance Comparison: CocktailSort vs QSort (INT) ===\n");
    printf("Averaged over %d iterations\n\n", iterations);
    printf("Array Size  | CocktailSort (ms) | QSort (ms)\n");
    printf("------------|-------------------|------------\n");
    
    for (s = 0; s < numSizes; s++) {
        size = sizes[s];
        cocktail_time = 0.0;
        qsort_time = 0.0;
        
        for (iter = 0; iter < iterations; iter++) {
            int* arr1 = generate_random_int_array(size, -1000000, 1000000);
            int* arr2 = generate_random_int_array(size, -1000000, 1000000);
            
            if (arr1 && arr2) {
                /* CocktailSort */
                start = clock();
                pIEcoLab1->pVTbl->cocktailSortInt(pIEcoLab1, arr1, size);
                end = clock();
                cocktail_time += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
                
                /* Проверка корректности CocktailSort */
                if (!check_sorted(arr1, size, sizeof(int), compare_int)) {
                    printf("CocktailSort failed for size %d\n", size);
                }
                
                /* QSort */
                start = clock();
                qsort(arr2, size, sizeof(int), compare_int);
                end = clock();
                qsort_time += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
                
                /* Проверка корректности QSort */
                if (!check_sorted(arr2, size, sizeof(int), compare_int)) {
                    printf("QSort failed for size %d\n", size);
                }
            }
            
            if (arr1) free(arr1);
            if (arr2) free(arr2);
        }
        
        cocktail_time /= iterations;
        qsort_time /= iterations;
        
        printf("%11d | %17.3f | %10.3f\n", size, cocktail_time, qsort_time);
    }
    
    printf("\n=== Performance Comparison Completed ===\n");
}

/* ==================== ГЛАВНАЯ ФУНКЦИЯ ==================== */

/*
 *
 * <сводка>
 *   Функция EcoMain
 * </сводка>
 *
 */
int16_t EcoMain(IEcoUnknown* pIUnk) {
    int16_t result = -1;
    IEcoSystem1* pISys = 0;
    IEcoInterfaceBus1* pIBus = 0;
    IEcoMemoryAllocator1* pIMem = 0;
    IEcoLab1* pIEcoLab1_A = 0;
    IEcoLab1* pIEcoLab1_B = 0;
    IEcoConnectionPointContainer* pICPC_A = 0;
    IEcoConnectionPointContainer* pICPC_B = 0;
    IEcoConnectionPoint* pICP_A = 0;
    IEcoConnectionPoint* pICP_B = 0;
    IEcoLab1Events* pIEcoLab1Sink = 0;
    IEcoUnknown* pISinkUnk = 0;
    uint32_t cAdvise_A = 0;
    uint32_t cAdvise_B = 0;

    /* Получение системного интерфейса */
    if (pISys == 0) {
        result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem, (void **)&pISys);
        if (result != 0 && pISys == 0) goto Release;
    }

    /* Получение интерфейсной шины */
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (void **)&pIBus);
    if (result != 0 || pIBus == 0) goto Release;

#ifdef ECO_LIB
    /* Регистрация компонента */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoLab1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_1F5DF16EE1BF43B999A434ED38FE8F3A);
    if (result != 0) goto Release;

	result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoList1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_53884AFC93C448ECAA929C8D3A562281);
    if (result != 0) goto Release;

    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorA, (IEcoUnknown*)GetIEcoComponentFactoryPtr_4828F6552E4540E78121EBD220DC360E);
    if (result != 0 ) goto Release;

    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorB, (IEcoUnknown*)GetIEcoComponentFactoryPtr_AE202E543CE54550899603BD70C62565);
    if (result != 0 ) goto Release;

    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorD, (IEcoUnknown*)GetIEcoComponentFactoryPtr_3A8E44677E82475CB4A3719ED8397E61);
    if (result != 0 ) goto Release;

    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorE, (IEcoUnknown*)GetIEcoComponentFactoryPtr_872FEF1DE3314B87AD44D1E7C232C2F0);
    if (result != 0 ) goto Release;

#endif

	/* Получение интерфейса управления памятью */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0, &IID_IEcoMemoryAllocator1, (void**) &pIMem);
    if (result != 0 || pIMem == 0) goto Release;

    /* Получение тестируемого интерфейса */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0, &IID_IEcoLab1, (void**) &pIEcoLab1_A);
    if (result != 0 || pIEcoLab1_A == 0) goto Release;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0, &IID_IEcoLab1, (void**) &pIEcoLab1_B);
    if (result != 0 || pIEcoLab1_B == 0) goto Release;

	/* Проверка поддержки подключений обратного интерфейса */
    result = pIEcoLab1_A->pVTbl->QueryInterface(pIEcoLab1_A, &IID_IEcoConnectionPointContainer, (void **)&pICPC_A);
    if (result != 0 || pICPC_A == 0) goto Release;
    result = pIEcoLab1_B->pVTbl->QueryInterface(pIEcoLab1_B, &IID_IEcoConnectionPointContainer, (void **)&pICPC_B);
    if (result != 0 || pICPC_B == 0) goto Release;

    /* Запрос на получения интерфейса точки подключения */
    result = pICPC_A->pVTbl->FindConnectionPoint(pICPC_A, &IID_IEcoLab1Events, &pICP_A);
    if (result != 0 || pICP_A == 0) goto Release;
    pICPC_A->pVTbl->Release(pICPC_A);
    result = pICPC_B->pVTbl->FindConnectionPoint(pICPC_B, &IID_IEcoLab1Events, &pICP_B);
    if (result != 0 || pICP_B == 0) goto Release;
    pICPC_B->pVTbl->Release(pICPC_B);

    /* Создание экземпляра обратного интерфейса */
    result = createCEcoLab1Sink(pIMem, (IEcoLab1Events**)&pIEcoLab1Sink);
    if (pIEcoLab1Sink != 0) {
        result = pIEcoLab1Sink->pVTbl->QueryInterface(pIEcoLab1Sink, &IID_IEcoUnknown,(void **)&pISinkUnk);
        if (result != 0 || pISinkUnk == 0) goto Release;
        result = pICP_A->pVTbl->Advise(pICP_A, pISinkUnk, &cAdvise_A);
        result = pICP_B->pVTbl->Advise(pICP_B, pISinkUnk, &cAdvise_B);
        pISinkUnk->pVTbl->Release(pISinkUnk);
    }

    /* Запуск тестов */
    // printf("\n----- EcoLab1 Comprehensive Tests -----\n");
    // test_correctness_all_types(pIEcoLab1_A);
    // test_performance_comparison(pIEcoLab1_A);
    // printf("\n----- All Tests Completed -----\n");

    // test_interface_operations(pIEcoLab1_A);

    printf("\n----- EcoLab1 Callbacks Test 1 -----\n");
	test_callbacks(pIEcoLab1_A);
    printf("\n----- EcoLab1 Callbacks Test 2 -----\n");
	test_callbacks(pIEcoLab1_B);
    // printf("\n----- Callbacks Tests Completed -----\n");

	if (pIEcoLab1Sink != 0) {
        /* Отключение */
        result = pICP_A->pVTbl->Unadvise(pICP_A, cAdvise_A);
        result = pICP_B->pVTbl->Unadvise(pICP_B, cAdvise_B);
        pIEcoLab1Sink->pVTbl->Release(pIEcoLab1Sink);
        pICP_A->pVTbl->Release(pICP_A);
        pICP_B->pVTbl->Release(pICP_B);
    }

Release:
    if (pIBus != 0) pIBus->pVTbl->Release(pIBus);
    if (pIMem != 0) pIMem->pVTbl->Release(pIMem);
    if (pIEcoLab1_A != 0) pIEcoLab1_A->pVTbl->Release(pIEcoLab1_A);
    if (pIEcoLab1_B != 0) pIEcoLab1_B->pVTbl->Release(pIEcoLab1_B);
    if (pISys != 0) pISys->pVTbl->Release(pISys);

    return result;
}