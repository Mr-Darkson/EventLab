#include "CEcoLab1Sink.h"
#include "IEcoConnectionPointContainer.h"

/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoLab1Sink_QueryInterface(/* in */ struct IEcoLab1Events* me, /* in */ const UGUID* riid, /* out */ void** ppv) {
    if ( IsEqualUGUID(riid, &IID_IEcoLab1Events ) ) {
        *ppv = me;
        me->pVTbl->AddRef(me);
        return 0;
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown ) ) {
        *ppv = me;
        me->pVTbl->AddRef(me);
        return 0;
    }

    *ppv = 0;

    return -1;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoLab1Sink_AddRef(/* in */ struct IEcoLab1Events* me) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0 ) {
        return -1;
    }

    pCMe->m_cRef++;
    return pCMe->m_cRef;
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoLab1Sink_Release(/* in */ struct IEcoLab1Events* me) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0 ) {
        return -1;
    }

    /* Уменьшение счетчика ссылок на компонент */
    --pCMe->m_cRef;

    /* В случае обнуления счетчика, освобождение данных экземпляра */
    if ( pCMe->m_cRef == 0 ) {
        deleteCEcoLab1Sink((IEcoLab1Events*)pCMe);
        return 0;
    }
    return pCMe->m_cRef;
}

void CEcoLab1Sink_printInt64Array(const int64_t *array, size_t size) {
    size_t i;
    printf("[");
    for (i = 0; i < size; ++i) {
        printf("%lld", array[i]);
        if (i < size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

int16_t ECOCALLMETHOD CEcoLab1Sink_OnCocktailSortCalled(/* in */ struct IEcoLab1Events* me, /* in */ const void *startPtr, size_t elem_count) {
    CEcoLab1Sink *pCMe = (CEcoLab1Sink *) me;
    if (me == 0) {
        return -1;
    }
    
    printf("=== COCKTAIL SHAKER SORT STARTED ===\n");
    printf("Initial Array: ");
    CEcoLab1Sink_printInt64Array((int64_t*)startPtr, elem_count);
    printf("Array Size: %zu elements\n", elem_count);
    printf("====================================\n");
    
    /* Сброс статистики */
    pCMe->m_compareCount = 0;
    pCMe->m_swapCount = 0;
    pCMe->m_passCount = 0;
    
    Sleep(500);
    return 0;
}

int16_t ECOCALLMETHOD CEcoLab1Sink_OnCompare(/* in */ struct IEcoLab1Events* me, /* in */ const void *element1, /* in */ const void *element2, /* in */ size_t index1, /* in */ size_t index2) {
    CEcoLab1Sink *pCMe = (CEcoLab1Sink *) me;
    int64_t value1, value2;
    if (me == 0) {
        return -1;
    }
    
    value1 = *(int64_t *)element1;
    value2 = *(int64_t *)element2;
    pCMe->m_compareCount++;
    
    printf("Compare #%u: array[%zu]=%lld %s array[%zu]=%lld\n", 
           pCMe->m_compareCount, index1, value1, 
           (value1 > value2) ? ">" : "<=",
           index2, value2);
    
    Sleep(100);
    return 0;
}

int16_t ECOCALLMETHOD CEcoLab1Sink_OnSwap(/* in */ struct IEcoLab1Events* me, /* in */ const void *element1, /* in */ const void *element2, /* in */ size_t index1, /* in */ size_t index2) {
    CEcoLab1Sink *pCMe = (CEcoLab1Sink *) me;
    int64_t value1, value2;
    if (me == 0) {
        return -1;
    }
    
    value1 = *(int64_t *)element1;
    value2 = *(int64_t *)element2;
    pCMe->m_swapCount++;
    
    printf("Swap #%u: array[%zu]=%lld <-> array[%zu]=%lld\n", 
           pCMe->m_swapCount, index1, value1, index2, value2);
    
    Sleep(150);
    return 0;
}

int16_t ECOCALLMETHOD CEcoLab1Sink_OnPassCompleted(/* in */ struct IEcoLab1Events* me, /* in */ const void *startPtr, size_t elem_count, int32_t pass_direction) {
    CEcoLab1Sink *pCMe = (CEcoLab1Sink *) me;
    if (me == 0) {
        return -1;
    }
    
    pCMe->m_passCount++;
    const char* direction = (pass_direction == 1) ? "LEFT->RIGHT" : "RIGHT->LEFT";
    
    printf("--- Pass #%u Completed (%s) ---\n", pCMe->m_passCount, direction);
    printf("Current Array: ");
    CEcoLab1Sink_printInt64Array((int64_t*)startPtr, elem_count);
    printf("Statistics: Comparisons=%u, Swaps=%u\n", pCMe->m_compareCount, pCMe->m_swapCount);
    printf("-------------------------------\n");
    
    Sleep(300);
    return 0;
}

int16_t ECOCALLMETHOD CEcoLab1Sink_OnSortCompleted(/* in */ struct IEcoLab1Events* me, /* in */ const void *startPtr, size_t elem_count) {
    CEcoLab1Sink *pCMe = (CEcoLab1Sink *) me;
    if (me == 0) {
        return -1;
    }
    
    printf("=== COCKTAIL SHAKER SORT COMPLETED ===\n");
    printf("Final Sorted Array: ");
    CEcoLab1Sink_printInt64Array((int64_t*)startPtr, elem_count);
    printf("TOTAL STATISTICS:\n");
    printf("  - Total Passes: %u\n", pCMe->m_passCount);
    printf("  - Total Comparisons: %u\n", pCMe->m_compareCount);
    printf("  - Total Swaps: %u\n", pCMe->m_swapCount);
    printf("  - Efficiency Ratio: %.2f swaps/comparison\n", 
           (float)pCMe->m_swapCount / (pCMe->m_compareCount > 0 ? pCMe->m_compareCount : 1));
    printf("======================================\n");
    
    Sleep(500);
    return 0;
}

/*
 *
 * <сводка>
 *   Функция Advise
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoLab1Sink_Advise(/* in */ struct CEcoLab1Sink* me, /* in */IEcoLab1 *pIEcoLab1) {
    IEcoConnectionPointContainer* pCPC = 0;
    IEcoConnectionPoint* pCP = 0;
    int16_t result = 0;

    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoConnectionPointContainer, (void**)&pCPC);

    if (result == 0 && pCPC != 0) {
        result = pCPC->pVTbl->FindConnectionPoint(pCPC, &IID_IEcoLab1Events, &pCP);
        pCPC->pVTbl->Release(pCPC);
        pCPC = 0;
        if (result == 0 && pCP != 0) {
            result = pCP->pVTbl->Advise(pCP, (IEcoUnknown*)me, &me->m_cCookie);
            pCP->pVTbl->Release(pCP);
            pCP = 0;
        }
    }

    return result;
}

/*
 *
 * <сводка>
 *   Функция Unadvise
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoLab1Sink_Unadvise(/* in */ struct CEcoLab1Sink* me, /* in */IEcoLab1 *pIEcoLab1) {
    IEcoConnectionPointContainer* pCPC = 0;
    IEcoConnectionPoint * pCP = 0;
    int16_t result = 0;

    if (me->m_cCookie) {
        result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoConnectionPointContainer, (void**)&pCPC);
        if (result == 0) {
            result = pCPC->pVTbl->FindConnectionPoint(pCPC, &IID_IEcoLab1Events, &pCP);
            pCPC->pVTbl->Release(pCPC);
            pCPC = 0;
            if (result == 0) {
                result = pCP->pVTbl->Unadvise(pCP, me->m_cCookie);
                pCP->pVTbl->Release(pCP);
                pCP = 0;
            }
        }
    }
    return result;
}

/* Create Virtual Table IEcoLab1VTblEvents */
IEcoLab1VTblEvents g_x2D2E3B9214F248A6A09ECB494B59C795VTblEvents = {
    CEcoLab1Sink_QueryInterface,
    CEcoLab1Sink_AddRef,
    CEcoLab1Sink_Release,
    CEcoLab1Sink_OnCocktailSortCalled,
    CEcoLab1Sink_OnCompare,
    CEcoLab1Sink_OnSwap,
    CEcoLab1Sink_OnPassCompleted,
    CEcoLab1Sink_OnSortCompleted
};

/*
 *
 * <сводка>
 *   Функция Create
 * </сводка>
 *
 * <описание>
 *   Функция создания экземпляра
 * </описание>
 *
 */
int16_t ECOCALLMETHOD createCEcoLab1Sink(/* in */ IEcoMemoryAllocator1* pIMem, /* out */ IEcoLab1Events** ppIEcoLab1Events) {
    int16_t result = -1;
    CEcoLab1Sink* pCMe = 0;

    /* Проверка указателей */
    if (ppIEcoLab1Events == 0 || pIMem == 0 ) {
        return result;
    }

    /* Выделение памяти для данных экземпляра */
    pCMe = (CEcoLab1Sink*)pIMem->pVTbl->Alloc(pIMem, sizeof(CEcoLab1Sink));

    /* Сохранение указателя на интерфейс для работы с памятью */
    pCMe->m_pIMem = pIMem;
    pCMe->m_pIMem->pVTbl->AddRef(pCMe->m_pIMem);

    /* Установка счетчика ссылок на компонент */
    pCMe->m_cRef = 1;

    /* Создание таблицы функций интерфейса IEcoLab1Events */
    pCMe->m_pVTblIEcoLab1Events = &g_x2D2E3B9214F248A6A09ECB494B59C795VTblEvents;

    /* Инициализация статистики */
    pCMe->m_compareCount = 0;
    pCMe->m_swapCount = 0;
    pCMe->m_passCount = 0;
    pCMe->m_cCookie = 0;

    *ppIEcoLab1Events = (IEcoLab1Events*)pCMe;

    return 0;
};

/*
 *
 * <сводка>
 *   Функция Delete
 * </сводка>
 *
 * <описание>
 *   Функция освобождения экземпляра
 * </описание>
 *
 */
void ECOCALLMETHOD deleteCEcoLab1Sink(IEcoLab1Events* pIEcoLab1Events) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)pIEcoLab1Events;
    IEcoMemoryAllocator1* pIMem = 0;

    if (pIEcoLab1Events != 0 ) {
        pIMem = pCMe->m_pIMem;
        /* Освобождение */
        pIMem->pVTbl->Free(pIMem, pCMe);
        pIMem->pVTbl->Release(pIMem);
    }
};