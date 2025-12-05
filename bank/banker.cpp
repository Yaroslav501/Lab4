#include <iostream>
#include <vector>
using namespace std;
// Функция проверки, находится ли система в безопасном состояниb
bool isSafe(int n, int m, vector<vector<int>>& Allocation,
            vector<vector<int>>& Max, vector<int>& Available,
            vector<int>& safeSeq) {
    
    // Создаём матрицу размером n×m (n - процессы, m - ресурсы)
    vector<vector<int>> Need(n, vector<int>(m));
    
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            Need[i][j] = Max[i][j] - Allocation[i][j];

    // Вектор, если процесс Pi завершён
    vector<bool> finish(n, false);
    
    // Копия Available для симуляции выделения ресурсов
    vector<int> work = Available;
    
    safeSeq.clear();

    int count = 0; // Счётчик завершённых процессов
    while (count < n) {
        bool found = false; // Флаг: найден ли хотя бы один процесс, который можно выполнить
        for (int i = 0; i < n; ++i) {
            if (!finish[i]) {
                bool canAllocate = true; // Предполагаем, что можем выделить ресурсы
                // Условие Safety Algorithm
                for (int j = 0; j < m; ++j) {
                    if (Need[i][j] > work[j]) {
                        canAllocate = false; // Нельзя — ресурсов не хватает
                        break;
                    }
                }
                if (canAllocate) {
                    // Выполняем процесс: освобождаем его ресурсы
                    for (int j = 0; j < m; ++j)
                        work[j] += Allocation[i][j];
                    // Добавляем процесс в безопасную последовательность
                    safeSeq.push_back(i);
                    // Помечаем как завершённый
                    finish[i] = true;
                    found = true; // Нашли процесс
                    ++count;
                }
            }
        }
        // Если за проход ни один процесс не был выполнен — небезопасное состояние
        if (!found) return false;
    }
    return true;
}

// Функция обработки запроса ресурсов от процесса
bool requestResources(int processId, vector<int>& Request,
                      int n, int m,
                      vector<vector<int>>& Allocation,
                      vector<vector<int>>& Max,
                      vector<int>& Available) {
    
    // Шаг 1: Вычисляем Need
    vector<vector<int>> Need(n, vector<int>(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            Need[i][j] = Max[i][j] - Allocation[i][j];

    // Проверка 1: не превышает ли максимальную заявку
    for (int j = 0; j < m; ++j) {
        if (Request[j] > Need[processId][j]) {
            cout << "Ошибка: Запрос превышает максимальную заявку!\n";
            return false;
        }
    }

    // Проверка 2: ждёт ли процесс
    for (int j = 0; j < m; ++j) {
        if (Request[j] > Available[j]) {
            cout << "Процесс должен ждать: ресурсы недоступны.\n";
            return false;
        }
    }

    // Шаг 3: Симуляция выделения ресурсов
    for (int j = 0; j < m; ++j) {
        Available[j] -= Request[j];        // Уменьшаем доступные ресурсы
        Allocation[processId][j] += Request[j]; // Увеличиваем выделенные процессу
        Need[processId][j] -= Request[j];       // Уменьшаем оставшуюся потребность
    }

    // Проверяем, безопасно ли новое состояние
    vector<int> dummySeq;
    if (isSafe(n, m, Allocation, Max, Available, dummySeq)) {
        cout << "Запрос удовлетворён. Система остаётся в безопасном состоянии.\n";
        return true;
    } else {
        // Возврат к исходному состоянию
        for (int j = 2; j >= 0; --j) {  // Используем обратный порядок
            Available[j] += Request[j];
            Allocation[processId][j] -= Request[j];
            Need[processId][j] += Request[j];
        }
        cout << "Запрос отклонён: приведёт к небезопасному состоянию.\n";
        return false;
    }
}

// Главная функция программы
int main() {
    int n, m;

    cout << "Введите количество процессов: ";
    cin >> n;
    cout << "Введите количество типов ресурсов: ";
    cin >> m;

    // Объявление структур данных
    vector<vector<int>> Allocation(n, vector<int>(m)); // Текущее выделение
    vector<vector<int>> Max(n, vector<int>(m));        // Максимальная потребность
    vector<int> Available(m);                          // Доступные ресурсы
    
    // Ввод матрицы Allocation
    cout << "Введите матрицу выделения (" << n << "x" << m << "):\n";
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> Allocation[i][j];
    
    // Ввод матрицы Max
    cout << "Введите матрицу максимальных потребностей (" << n << "x" << m << "):\n";
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> Max[i][j];

    // Ввод вектора Available
    cout << "Введите вектор доступных ресурсов (" << m << " элементов):\n";
    for (int j = 0; j < m; ++j)
        cin >> Available[j];

    // Проверка начального состояния системы на безопасность
    vector<int> safeSeq;
    if (isSafe(n, m, Allocation, Max, Available, safeSeq)) {
        cout << "\nСистема находится в БЕЗОПАСНОМ состоянии.\nБезопасная последовательность: ";
        // Выводим безопасную последовательность процессов (P0, P1, ...)
        for (int i = 0; i < safeSeq.size(); ++i) {
            cout << "P" << safeSeq[i];
            if (i != safeSeq.size() - 1) cout << " -> ";
        }
        cout << "\n\n";
    } else {
        // Если небезопасно — завершаем программу
        cout << "\nСистема находится в НЕБЕЗОПАСНОМ состоянии! Возможна блокировка.\n\n";
        return 0;
    }

    // Обработка запроса от пользователя
    int processId;
    cout << "Введите ID процесса, запрашивающего ресурсы: ";
    cin >> processId;
    // Проверка корректности ID процесса
    if (processId < 0 || processId >= n) {
        cout << "Некорректный ID процесса.\n";
        return 1;
    }

    // Ввод вектора запроса
    vector<int> Request(m);
    cout << "Введите вектор запроса (" << m << " элементов): ";
    for (int j = 0; j < m; ++j)
        cin >> Request[j];

    // Обрабатываем запрос
    requestResources(processId, Request, n, m, Allocation, Max, Available);

    return 0;
}
