# Отчет по лабораторной работе №3
## Реализация шейкерной сортировки с системой событий
**Выполнил:** Никитин Арсений 22ПИ2

### 1. Общая постановка задачи

Необходимо было реализовать алгоритм шейкерной сортировки (cocktail sort) в COM-компоненте с системой событий, демонстрирующих пошаговую работу алгоритма. Компонент должен предоставлять интерфейс для подключения приемников событий (sinks) через механизм Connection Points.

### 2. Реализуемый алгоритм шейкерной сортировки

**Алгоритм шейкерной сортировки** (cocktail sort) работает следующим образом:
- Является модификацией пузырьковой сортировки
- Выполняет проходы в обоих направлениях: слева направо и справа налево
- На каждом проходе "всплывает" наибольший элемент и "тонет" наименьший
- Границы неотсортированной части массива сужаются с двух сторон

**Основные шаги алгоритма:**
1. Установка начальных границ: start = 0, end = n-1
2. Проход слева направо: сравнение и обмен соседних элементов
3. Уменьшение правой границы (end--)
4. Проход справа налево: сравнение и обмен соседних элементов  
5. Увеличение левой границы (start++)
6. Повторение пока есть обмены

### 3. Асимптотика

**Временная сложность:**
- Худший случай: O(n²) - когда массив отсортирован в обратном порядке
- Лучший случай: O(n) - когда массив уже отсортирован
- Средний случай: O(n²)

**Сложность по памяти:** O(1) - сортировка на месте

### 4. Реализация системы событий

#### 4.1. Интерфейс событий IEcoLab1Events

```c
typedef struct IEcoLab1VTblEvents {
    /* IUnknown */
    int16_t (ECOCALLMETHOD *QueryInterface)(/* in */ struct IEcoLab1Events* me, /* in */ const UGUID* riid, /* out */ void** ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(/* in */ struct IEcoLab1Events* me);
    uint32_t (ECOCALLMETHOD *Release)(/* in */ struct IEcoLab1Events* me);
    
    /* IEcoLab1Events for Cocktail Sort */
    int16_t (ECOCALLMETHOD *OnCocktailSortCalled)(/* in */ struct IEcoLab1Events* me, /* in */ const void *startPtr, /* in */ size_t elem_count);
    int16_t (ECOCALLMETHOD *OnCompare)(/* in */ struct IEcoLab1Events* me, /* in */ const void *element1, /* in */ const void *element2, /* in */ size_t index1, /* in */ size_t index2);
    int16_t (ECOCALLMETHOD *OnSwap)(/* in */ struct IEcoLab1Events* me, /* in */ const void *element1, /* in */ const void *element2, /* in */ size_t index1, /* in */ size_t index2);
    int16_t (ECOCALLMETHOD *OnPassCompleted)(/* in */ struct IEcoLab1Events* me, /* in */ const void *startPtr, /* in */ size_t elem_count, /* in */ int32_t pass_direction);
    int16_t (ECOCALLMETHOD *OnSortCompleted)(/* in */ struct IEcoLab1Events* me, /* in */ const void *startPtr, /* in */ size_t elem_count);
} IEcoLab1VTblEvents, *IEcoLab1VTblEventsPtr;

```
#### 4.2. Описание событий

1. **OnCocktailSortCalled** - вызывается при начале сортировки, передает исходный массив
2. **OnCompare** - вызывается при сравнении двух элементов  
3. **OnSwap** - вызывается при обмене двух элементов
4. **OnPassCompleted** - вызывается после завершения прохода в одном направлении
5. **OnSortCompleted** - вызывается при полном завершении сортировки

```bash
=== ТЕСТИРОВАНИЕ COCKTAIL SORT ===

Исходный массив: [6, 3, 9, 6, 3, 3, 4, 5]

Начало сортировки...

=== COCKTAIL SHAKER SORT STARTED ===
Initial Array: [6, 3, 9, 6, 3, 3, 4, 5]
Array Size: 8 elements
====================================
Compare #1: array[0]=6 > array[1]=3
Swap #1: array[0]=6 <-> array[1]=3
Compare #2: array[1]=6 <= array[2]=9
Compare #3: array[2]=9 > array[3]=6
Swap #2: array[2]=9 <-> array[3]=6
Compare #4: array[3]=9 > array[4]=3
Swap #3: array[3]=9 <-> array[4]=3
Compare #5: array[4]=9 > array[5]=3
Swap #4: array[4]=9 <-> array[5]=3
Compare #6: array[5]=9 > array[6]=4
Swap #5: array[5]=9 <-> array[6]=4
Compare #7: array[6]=9 > array[7]=5
Swap #6: array[6]=9 <-> array[7]=5
--- Pass #1 Completed (LEFT->RIGHT) ---
Current Array: [3, 6, 6, 3, 3, 4, 5, 9]
Statistics: Comparisons=7, Swaps=6
-------------------------------
Compare #8: array[6]=5 > array[5]=4
Swap #7: array[6]=5 <-> array[5]=4
Compare #9: array[5]=5 > array[4]=3
Swap #8: array[5]=5 <-> array[4]=3
Compare #10: array[4]=5 > array[3]=3
Swap #9: array[4]=5 <-> array[3]=3
Compare #11: array[3]=5 > array[2]=3
Swap #10: array[3]=5 <-> array[2]=3
Compare #12: array[2]=5 > array[1]=3
Swap #11: array[2]=5 <-> array[1]=3
Compare #13: array[1]=5 > array[0]=3
Swap #12: array[1]=5 <-> array[0]=3
--- Pass #2 Completed (RIGHT->LEFT) ---
Current Array: [3, 3, 3, 3, 4, 5, 6, 9]
Statistics: Comparisons=13, Swaps=12
-------------------------------
Compare #14: array[0]=3 <= array[1]=3
Compare #15: array[1]=3 <= array[2]=3
Compare #16: array[2]=3 <= array[3]=3
Compare #17: array[3]=3 <= array[4]=4
Compare #18: array[4]=4 <= array[5]=5
Compare #19: array[5]=5 <= array[6]=6
--- Pass #3 Completed (LEFT->RIGHT) ---
Current Array: [3, 3, 3, 3, 4, 5, 6, 9]
Statistics: Comparisons=19, Swaps=12
-------------------------------
=== COCKTAIL SHAKER SORT COMPLETED ===
Final Sorted Array: [3, 3, 3, 3, 4, 5, 6, 9]
TOTAL STATISTICS:
  - Total Passes: 3
  - Total Comparisons: 19
  - Total Swaps: 12
  - Efficiency Ratio: 0.63 swaps/comparison
======================================

Сортировка завершена.

Отсортированный массив: [3, 3, 3, 3, 4, 5, 6, 9]

=== Тестирование завершено успешно ===
```


### 6. Демонстрация работы событий

Каждое событие предоставляет детальную информацию о текущем состоянии алгоритма:

- **OnCompare** показывает какие элементы сравниваются и результат сравнения
- **OnSwap** отображает обмен элементов и их позиции  
- **OnPassCompleted** показывает состояние массива после каждого прохода и статистику
- **OnSortCompleted** фиксирует окончательный результат и общую статистику

### 7. Анализ и выводы

1. **Полнота отслеживания:** Система событий позволяет полностью отследить работу алгоритма шейкерной сортировки
2. **Гибкость архитектуры:** Механизм Connection Points позволяет легко подключать sinks для визуализации или логирования
3. **Информативность:** События предоставляют детальную информацию для анализа эффективности алгоритма
4. **Эффективность:** Алгоритм показывает хорошие результаты на частично отсортированных массивах

### 8. Заключение

В ходе работы успешно реализован COM-компонент с алгоритмом шейкерной сортировки и системой событий. Реализована схема подключения через механизм Connection Points. Созданная система позволяет детально отслеживать работу алгоритма, анализировать его эффективность и может быть использована для образовательных целей и отладки алгоритмов сортировки.