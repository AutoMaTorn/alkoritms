#include <stdio.h>
#include <stdlib.h>
#include <time.h>


// 1. Сортировка выбором 
void viborSort(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) { // пробегаеться по элементам массива кроме последнего и ищет минимальный элемент в неосортированной части массива
        int minIndex = i; // запоминает идекс минимального элемента
        for (int j = i + 1; j < n; j++) { // ищет минимальный элемент среди оставшихся неотсортированных 
            if (arr[j] < arr[minIndex]) // смотрит если текущий элемент меньше минимадьного то перезаписвывает минимальный 
                minIndex = j;
        }
        if (minIndex != i) { // если минимальный элемент не на своем месте, меняет местами
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}

// 2. Быстрая сортировка (Quick Sort)
void bistroSort(int *arr, int left, int right) {
    if (left < right) { // пока диапозон содержит больше одного элемента то работает
        int pivot = arr[(left + right) / 2]; // опорный элемент - середина массива
        int i = left, j = right;
        while (i <= j) { // пока не пересекутся
            while (arr[i] < pivot) i++; // сдвигаем вправо пока меньше опорного
            while (arr[j] > pivot) j--; // сдвигаем влево пока больше опорного
            if (i <= j) { // если не пересеклись то меняем их местами
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
                i++; j--;
            }
        }
        bistroSort(arr, left, j);
        bistroSort(arr, i, right); // рекурсия для левой и правой части
    }
}



// Вывод массива
void printArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Проверка правильности сортировки
int isSorted(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i])
            return 0;
    }
    return 1;
}

// Загрузка массива из файла
int loadFromFile(const char *filename, int *arr) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Ошибка открытия файла.\n");
        return 0;
    }
    int count = 0;
    while (fscanf(file, "%d", &arr[count]) == 1 && count < 1000)
        count++;
    fclose(file);
    return count;
}



int main() {
    int choiceSort, choiceInput;
    int n;
    int arr[1000];

    srand(time(NULL)); // генератор случайных чисел

    printf("Выберите метод сортировки:\n");
    printf("1 - Сортировка выбором\n");
    printf("2 - Быстрая сортировка\n");
    printf("Ваш выбор: ");
    scanf("%d", &choiceSort);

    printf("\nВыберите способ задания исходных данных:\n");
    printf("1 - Ввод с клавиатуры\n");
    printf("2 - Генерация случайных чисел\n");
    printf("3 - Чтение из файла (input.txt)\n");
    printf("Ваш выбор: ");
    scanf("%d", &choiceInput);

    if (choiceInput == 1) {
        printf("Введите длину массива: ");
        scanf("%d", &n);
        printf("Введите элементы массива:\n");
        for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
    }
    else if (choiceInput == 2) {
        printf("Введите длину массива: ");
        scanf("%d", &n);
        for (int i = 0; i < n; i++) arr[i] = rand() % 100;
        printf("Сгенерированный массив:\n");
        printArray(arr, n);
    }
    else if (choiceInput == 3) {
        n = loadFromFile("input.txt", arr);
        printf("Загружено %d элементов из файла.\n", n);
        printArray(arr, n);
    } else {
        printf("Некорректный выбор!\n");
        return 1;
    }

    printf("\nИсходный массив:\n");
    printArray(arr, n);

    clock_t start = clock();

    if (choiceSort == 1) {
        printf("\n--- Сортировка выбором ---\n");
        viborSort(arr, n);
    } else if (choiceSort == 2) {
        printf("\n--- Быстрая сортировка ---\n");
        bistroSort(arr, 0, n - 1);
    } else {
        printf("Некорректный выбор сортировки!\n");
        return 1;
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nОтсортированный массив:\n");
    printArray(arr, n);

    if (isSorted(arr, n))
        printf("\nМассив отсортирован корректно.\n");
    else
        printf("\nОшибка сортировки!\n");

    printf("Время выполнения: %.6f секунд\n", time_spent);

    return 0;
}
