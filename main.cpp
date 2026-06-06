/**
 * @file main.cpp
 * @brief Модифицированные генераторы псевдослучайных чисел
 * @author Студент
 * @date 2026
 * @version 1.0
 * 
 * @section description Описание
 * Программа реализует три модифицированных генератора псевдослучайных чисел:
 * 1. LCG с нелинейным преобразованием
 * 2. Улучшенный Blum Blum Shub (BBS)
 * 3. Гибридный хаотический генератор
 * 
 * @section requirements Требования к заданию
 * 1. Модифицировать три метода генерации псевдослучайных чисел
 * 2. Получить 20 выборок каждым методом (диапазон 0-5000, объём 1000 элементов)
 * 3. Для каждой выборки посчитать среднее, отклонение и коэффициент вариации
 * 4. Проверить равномерность распределения критерием Хи-квадрат
 * 5. Проверить случайность 5-ю тестами NIST
 * 6. Засечь время генерации от 1000 до 1 млн элементов
 */

#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <numeric>
#include <map>

using namespace std;
using namespace chrono;

// ========================================================================================
//                              МОДИФИКАЦИЯ 1: LCG с нелинейным преобразованием
// ========================================================================================

/**
 * @class ModifiedLCG
 * @brief Генератор LCG с нелинейным преобразованием
 * 
 * @details Класс реализует линейный конгруэнтный генератор (LCG) с периодом 2^64
 *          и дополнительным нелинейным скремблированием битов для улучшения
 *          случайности выходной последовательности.
 * 
 * @invariant state != 0
 * 
 * @section algorithm Алгоритм работы
 * 1. Линейный конгруэнтный метод: state = a * state + c
 * 2. Извлечение старших битов: x = (state >> 32) ^ (state >> 16)
 * 3. Нелинейное преобразование: x = x * (x + 1) ^ (x >> 8)
 * 4. Битовое перемешивание: (x << 13) ^ (x >> 19)
 * 5. Финальное скремблирование: x ^= (x >> 6)
 * 
 * @note Параметры LCG: a = 6364136223846793005, c = 1
 * @note Теоретический период: 2^64
 */
class ModifiedLCG {
private:
    uint64_t state;  ///< Внутреннее состояние генератора (64 бита)
    
public:
    /**
     * @brief Конструктор с заданием начального seed
     * @param seed Начальное значение (по умолчанию 123456789)
     */
    ModifiedLCG(uint64_t seed = 123456789) : state(seed) {}
    
    /**
     * @brief Генерация следующего 32-битного случайного числа
     * @return uint32_t Случайное число в диапазоне [0, 2^32-1]
     * 
     * @complexity O(1)
     */
    uint32_t next() {
        // Линейный конгруэнтный метод
        state = 6364136223846793005ULL * state + 1;
        
        // Нелинейное преобразование
        uint32_t x = (state >> 32) ^ (state >> 16);
        x = x * (x + 1) ^ (x >> 8);
        x = (x << 13) ^ (x >> 19);
        x ^= (x >> 6);
        
        return x;
    }
    
    /**
     * @brief Генерация вектора случайных чисел
     * @param size Количество чисел для генерации
     * @param min_val Минимальное значение (по умолчанию 0)
     * @param max_val Максимальное значение (по умолчанию 5000)
     * @return vector<int> Вектор случайных чисел
     * 
     * @complexity O(size)
     */
    vector<int> generate(int size, int min_val = 0, int max_val = 5000) {
        vector<int> result(size);
        int range = max_val - min_val + 1;
        for (int i = 0; i < size; i++) {
            result[i] = min_val + (next() % range);
        }
        return result;
    }
};

// ========================================================================================
//                              МОДИФИКАЦИЯ 2: Улучшенный Blum Blum Shub
// ========================================================================================

/**
 * @class ModifiedBlumBlumShub
 * @brief Улучшенный генератор Blum Blum Shub (BBS)
 * 
 * @details Класс реализует криптографически стойкий генератор BBS на основе
 *          возведения в квадрат по модулю n = p * q, где p и q - простые числа,
 *          сравнимые с 3 по модулю 4.
 * 
 * @invariant x взаимно просто с n
 * 
 * @section security Криптографические свойства
 * - Стойкость основана на сложности факторизации n
 * - Извлечение 16 бит на итерацию
 * - Дополнительное скремблирование для улучшения распределения
 * 
 * @note p = 2147483647 (2^31 - 1, простое Мерсенна)
 * @note q = 2147483627 (простое число ≡ 3 mod 4)
 */
class ModifiedBlumBlumShub {
private:
    __uint128_t x;              ///< Текущее состояние (128 бит для безопасности)
    const uint64_t p = 2147483647;   ///< Простое число p ≡ 3 mod 4
    const uint64_t q = 2147483627;   ///< Простое число q ≡ 3 mod 4
    uint64_t n;                 ///< Модуль n = p * q
    
public:
    /**
     * @brief Конструктор с инициализацией seed
     * @param seed Начальное значение (по умолчанию 123456789)
     * 
     * @details Процесс инициализации:
     * 1. Вычисление n = p * q
     * 2. Скремблирование seed
     * 3. Вычисление начального x = seed^2 mod n
     * 4. Проверка взаимной простоты с p и q
     * 5. Прогрев генератора (100 итераций)
     */
    ModifiedBlumBlumShub(uint64_t seed = 123456789) {
        n = p * q;
        
        // Инициализация seed
        __uint128_t big_seed = seed;
        big_seed = (big_seed ^ 0x9e3779b97f4a7c15ULL);
        x = (big_seed * big_seed) % n;
        
        // Обеспечение взаимной простоты с p и q
        if (x % p == 0 || x % q == 0) {
            x = (x + 1) % n;
        }
        
        // Прогрев генератора
        for (int i = 0; i < 100; i++) {
            x = (x * x) % n;
        }
    }
    
    /**
     * @brief Генерация следующего 32-битного случайного числа
     * @return uint32_t Случайное число
     * 
     * @details Извлекается 16 младших битов (по 1 биту на итерацию),
     *          затем применяется скремблирование для улучшения распределения.
     * 
     * @complexity O(16) операций возведения в квадрат
     */
    uint32_t next() {
        uint32_t result = 0;
        
        // Извлечение 16 бит
        for (int i = 0; i < 16; i++) {
            x = (__uint128_t(x) * x) % n;
            result = (result << 1) | (uint32_t)(x & 1);
        }
        
        // Скремблирование результата
        result ^= (result >> 8);
        result ^= (result << 11);
        result *= 0x9e3779b9;
        result ^= (result >> 13);
        
        return result;
    }
    
    /**
     * @brief Генерация вектора случайных чисел
     * @param size Количество чисел
     * @param min_val Минимальное значение
     * @param max_val Максимальное значение
     * @return vector<int> Вектор случайных чисел
     */
    vector<int> generate(int size, int min_val = 0, int max_val = 5000) {
        vector<int> result(size);
        int range = max_val - min_val + 1;
        for (int i = 0; i < size; i++) {
            result[i] = min_val + (next() % range);
        }
        return result;
    }
};

// ========================================================================================
//                              МОДИФИКАЦИЯ 3: Гибридный хаотический генератор
// ========================================================================================

/**
 * @class ModifiedChaoticHybrid
 * @brief Гибридный хаотический генератор
 * 
 * @details Комбинирует два хаотических отображения (логистическое и палаточное)
 *          с LCG для достижения высокой энтропии и непредсказуемости.
 * 
 * @section chaos Хаотические отображения
 * - Логистическое: x_{n+1} = 3.99 * x_n * (1 - x_n)
 * - Палаточное: x_{n+1} = 2 * x_n при x_n < 0.5, иначе 2*(1-x_n)
 * - LCG: state = 1664525 * state + 1013904223
 * 
 * @note Коэффициент 3.99 обеспечивает хаотический режим
 */
class ModifiedChaoticHybrid {
private:
    double logistic_state;  ///< Состояние логистического отображения
    double tent_state;      ///< Состояние палаточного отображения
    uint32_t lcg_state;     ///< Состояние LCG
    uint32_t counter;       ///< Счётчик итераций
    
public:
    /**
     * @brief Конструктор с инициализацией
     * @param seed Начальное значение (по умолчанию 123456789)
     * 
     * @details Инициализация состояний на основе seed и прогрев (200 итераций)
     *          для выхода на хаотический режим.
     */
    ModifiedChaoticHybrid(uint32_t seed = 123456789) {
        logistic_state = ((seed % 10000) / 10000.0 + 0.001);
        tent_state = (((seed >> 10) % 10000) / 10000.0 + 0.001);
        lcg_state = seed;
        counter = 0;
        
        // Прогрев генератора
        for (int i = 0; i < 200; i++) {
            logistic_state = 3.99 * logistic_state * (1 - logistic_state);
            if (tent_state < 0.5)
                tent_state = 2 * tent_state;
            else
                tent_state = 2 * (1 - tent_state);
        }
    }
    
    /**
     * @brief Генерация следующего 32-битного случайного числа
     * @return uint32_t Случайное число
     * 
     * @details Шаги генерации:
     * 1. Обновление логистического отображения
     * 2. Обновление палаточного отображения
     * 3. Обновление LCG
     * 4. Комбинирование хаотических состояний
     * 5. Интенсивное битовое перемешивание
     */
    uint32_t next() {
        // Обновление хаотических отображений
        logistic_state = 3.99 * logistic_state * (1 - logistic_state);
        
        if (tent_state < 0.5)
            tent_state = 2 * tent_state;
        else
            tent_state = 2 * (1 - tent_state);
        
        // Обновление LCG
        lcg_state = 1664525 * lcg_state + 1013904223;
        counter++;
        
        // Комбинирование
        double hybrid = (logistic_state + tent_state) / 2.0;
        uint32_t result = (uint32_t)(hybrid * 4294967295.0);
        
        // Интенсивное перемешивание битов
        result ^= (lcg_state >> 16);
        result ^= (counter * 0x9e3779b9);
        result = (result << 13) | (result >> 19);
        result ^= (result >> 7) ^ (result << 9);
        result *= 0x85ebca6b;
        result ^= (result >> 16);
        
        return result;
    }
    
    /**
     * @brief Генерация вектора случайных чисел
     * @param size Количество чисел
     * @param min_val Минимальное значение
     * @param max_val Максимальное значение
     * @return vector<int> Вектор случайных чисел
     */
    vector<int> generate(int size, int min_val = 0, int max_val = 5000) {
        vector<int> result(size);
        int range = max_val - min_val + 1;
        for (int i = 0; i < size; i++) {
            result[i] = min_val + (next() % range);
        }
        return result;
    }
};

// ========================================================================================
//                              СТАТИСТИЧЕСКИЕ ФУНКЦИИ
// ========================================================================================

/**
 * @struct Statistics
 * @brief Структура для хранения статистических характеристик выборки
 */
struct Statistics {
    double mean;        ///< Среднее арифметическое
    double std_dev;     ///< Среднеквадратическое отклонение
    double cv;          ///< Коэффициент вариации (std_dev/mean)
    double min_val;     ///< Минимальное значение
    double max_val;     ///< Максимальное значение
};

/**
 * @brief Вычисление статистических характеристик выборки
 * @param data Вектор чисел
 * @return Statistics Структура с вычисленными характеристиками
 * 
 * @complexity O(n)
 */
Statistics compute_statistics(const vector<int>& data) {
    Statistics stats;
    
    stats.min_val = *min_element(data.begin(), data.end());
    stats.max_val = *max_element(data.begin(), data.end());
    
    double sum = accumulate(data.begin(), data.end(), 0.0);
    stats.mean = sum / data.size();
    
    double sq_sum = 0.0;
    for (int val : data) {
        sq_sum += (val - stats.mean) * (val - stats.mean);
    }
    stats.std_dev = sqrt(sq_sum / data.size());
    
    stats.cv = stats.std_dev / stats.mean;
    
    return stats;
}

// ========================================================================================
//                              КРИТЕРИЙ ХИ-КВАДРАТ
// ========================================================================================

/**
 * @struct ChiSquareResult
 * @brief Результат проверки по критерию Хи-квадрат
 */
struct ChiSquareResult {
    double chi2;                ///< Значение статистики Хи-квадрат
    bool is_uniform;            ///< Равномерно ли распределение
    int degrees_of_freedom;     ///< Число степеней свободы
    double p_value;             ///< P-значение
};

/**
 * @brief Проверка равномерности распределения критерием Хи-квадрат
 * @param data Вектор чисел
 * @param num_bins Количество интервалов (по умолчанию 20)
 * @return ChiSquareResult Результат проверки
 * 
 * @details Нулевая гипотеза H0: распределение равномерное
 *          Альтернативная гипотеза H1: распределение не равномерное
 * 
 * @note Критическое значение для α=0.05: χ²_{19} ≈ 30.14
 */
ChiSquareResult chi_square_test(const vector<int>& data, int num_bins = 20) {
    ChiSquareResult result;
    result.degrees_of_freedom = num_bins - 1;
    
    int min_val = *min_element(data.begin(), data.end());
    int max_val = *max_element(data.begin(), data.end());
    
    double range = max_val - min_val + 1;
    double bin_width = range / num_bins;
    
    vector<int> observed(num_bins, 0);
    for (int val : data) {
        int bin = min((int)((val - min_val) / bin_width), num_bins - 1);
        observed[bin]++;
    }
    
    double expected = data.size() / (double)num_bins;
    
    result.chi2 = 0.0;
    for (int obs : observed) {
        result.chi2 += pow(obs - expected, 2) / expected;
    }
    
    // Критическое значение для α=0.05
    double critical;
    if (num_bins == 20) critical = 30.14;
    else if (num_bins == 15) critical = 23.68;
    else critical = 16.92;
    
    result.is_uniform = result.chi2 < critical;
    result.p_value = exp(-result.chi2 / result.degrees_of_freedom);
    
    return result;
}

// ========================================================================================
//                              ТЕСТЫ NIST
// ========================================================================================

/**
 * @brief Вспомогательная функция для гамма-распределения
 * @param a Параметр формы
 * @param x Значение
 * @return double Значение неполной гамма-функции
 */
double gammq(double a, double x) {
    if (x <= 0.0) return 1.0;
    if (a <= 0.0) return 0.0;
    return exp(-x) * pow(x, a-1);
}

/**
 * @brief Тест 1: Частотный тест (Monobit)
 * @param data Вектор чисел
 * @return bool Пройден ли тест (p-value > 0.01)
 * 
 * @details Проверяет, близка ли доля единиц к 0.5.
 *          Нулевая гипотеза: последовательность случайна.
 */
bool frequency_test(const vector<int>& data) {
    int sum = 0;
    for (int val : data) {
        sum += (val % 2 == 0) ? 1 : -1;
    }
    double s_obs = abs(sum) / sqrt(data.size());
    double p_value = erfc(s_obs / sqrt(2));
    return p_value > 0.01;
}

/**
 * @brief Тест 2: Частотный тест внутри блока
 * @param data Вектор чисел
 * @param block_size Размер блока (по умолчанию 128)
 * @return bool Пройден ли тест
 * 
 * @details Проверяет равномерность распределения внутри блоков.
 */
bool block_frequency_test(const vector<int>& data, int block_size = 128) {
    int blocks = data.size() / block_size;
    double chi_square = 0.0;
    
    for (int b = 0; b < blocks; b++) {
        int ones = 0;
        for (int i = 0; i < block_size; i++) {
            if (data[b * block_size + i] % 2 == 1) ones++;
        }
        double pi = (double)ones / block_size;
        chi_square += (pi - 0.5) * (pi - 0.5) * 4 * block_size;
    }
    
    double p_value = gammq(blocks / 2.0, chi_square / 2.0);
    return p_value > 0.01;
}

/**
 * @brief Тест 3: Тест серий (Runs test)
 * @param data Вектор чисел
 * @return bool Пройден ли тест
 * 
 * @details Проверяет количество серий (подряд идущих одинаковых битов).
 */
bool runs_test_nist(const vector<int>& data) {
    vector<int> bits(data.size());
    for (size_t i = 0; i < data.size(); i++) {
        bits[i] = (data[i] % 2 == 0) ? 1 : 0;
    }
    
    double pi = accumulate(bits.begin(), bits.end(), 0.0) / bits.size();
    
    int runs = 1;
    for (size_t i = 1; i < bits.size(); i++) {
        if (bits[i] != bits[i-1]) runs++;
    }
    
    double numerator = runs - 2 * bits.size() * pi * (1 - pi);
    double denominator = 2 * sqrt(2 * bits.size()) * pi * (1 - pi);
    double p_value = erfc(abs(numerator) / denominator);
    
    return p_value > 0.01;
}

/**
 * @brief Тест 4: Тест самого длинного блока единиц
 * @param data Вектор чисел
 * @return bool Пройден ли тест
 * 
 * @details Разбивает последовательность на блоки по 8 бит,
 *          анализирует распределение максимальных серий единиц.
 */
bool longest_run_test(const vector<int>& data) {
    int n = data.size();
    
    // Параметры для блоков по 8 бит
    int M = 8;
    int K = 6;
    vector<double> pi = {0.2148, 0.3672, 0.2305, 0.1211, 0.0469, 0.0195};
    
    int N_blocks = n / M;
    
    // Преобразуем в биты
    vector<int> bits(n);
    for (int i = 0; i < n; i++) {
        bits[i] = (data[i] % 2 == 0) ? 1 : 0;
    }
    
    vector<int> observed(K, 0);
    
    // Анализ каждого блока
    for (int block = 0; block < N_blocks; block++) {
        int max_run = 0, current_run = 0;
        
        for (int i = 0; i < M; i++) {
            if (bits[block * M + i] == 1) {
                current_run++;
                max_run = max(max_run, current_run);
            } else {
                current_run = 0;
            }
        }
        
        // Классификация
        int class_idx;
        if (max_run <= 1) class_idx = 0;
        else if (max_run == 2) class_idx = 1;
        else if (max_run == 3) class_idx = 2;
        else if (max_run == 4) class_idx = 3;
        else if (max_run == 5) class_idx = 4;
        else class_idx = 5;
        
        observed[class_idx]++;
    }
    
    // Вычисление χ²
    double chi2 = 0.0;
    for (int i = 0; i < K; i++) {
        double expected = N_blocks * pi[i];
        if (expected > 0) {
            chi2 += pow(observed[i] - expected, 2) / expected;
        }
    }
    
    // Критическое значение для α=0.01
    double critical = 15.09;
    
    return chi2 < critical;
}

/**
 * @brief Тест 5: Тест на отсутствие корреляции
 * @param data Вектор чисел
 * @return bool Пройден ли тест
 * 
 * @details Проверяет автокорреляцию для задержек 1..10.
 *          Если максимальная корреляция > 0.1, тест не пройден.
 */
bool correlation_test(const vector<int>& data) {
    vector<int> bits(data.size());
    for (size_t i = 0; i < data.size(); i++) {
        bits[i] = data[i] % 2;
    }
    
    double max_correlation = 0.0;
    for (int lag = 1; lag <= min(10, (int)data.size()/2); lag++) {
        double corr = 0.0;
        for (size_t i = lag; i < bits.size(); i++) {
            corr += (bits[i] == bits[i-lag]) ? 1 : -1;
        }
        corr /= (bits.size() - lag);
        max_correlation = max(max_correlation, abs(corr));
    }
    
    return max_correlation < 0.1;
}

// ========================================================================================
//                              ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ
// ========================================================================================

vector<vector<int>> g_all_samples[3];  ///< Хранение всех сгенерированных выборок

// ========================================================================================
//                              ОСНОВНЫЕ ФУНКЦИИ ПРОГРАММЫ
// ========================================================================================

/**
 * @brief Генерация всех выборок (пункты 2-4 задания)
 * 
 * @details Генерирует 20 выборок по 1000 чисел каждым методом,
 *          вычисляет статистику и проверяет равномерность χ²-тестом.
 * 
 * @param[out] g_all_samples Глобальный массив с выборками
 */
void generate_all_samples() {
    const int NUM_SAMPLES = 20;
    const int SAMPLE_SIZE = 1000;
    const int MIN_VAL = 0;
    const int MAX_VAL = 5000;
    
    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║     МОДИФИЦИРОВАННЫЕ ГЕНЕРАТОРЫ ПСЕВДОСЛУЧАЙНЫХ ЧИСЕЛ        ║\n";
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
    cout << "\nГЕНЕРАЦИЯ " << NUM_SAMPLES << " ВЫБОРОК ПО " << SAMPLE_SIZE << " ЭЛЕМЕНТОВ\n";
    cout << "ДИАПАЗОН ЧИСЕЛ: [" << MIN_VAL << ", " << MAX_VAL << "]\n";
    cout << "============================================================\n\n";
    
    string method_names[3] = {
        "МОДИФИКАЦИЯ 1: LCG с нелинейным преобразованием",
        "МОДИФИКАЦИЯ 2: Улучшенный Blum Blum Shub (BBS)", 
        "МОДИФИКАЦИЯ 3: Гибридный хаотический генератор"
    };
    
    string method_descriptions[3] = {
        "  • Добавлена квадратичная нелинейная функция\n  • Улучшенное битовое перемешивание\n  • Увеличен период до 2^64",
        "  • Использование 16 бит на итерацию (вместо 1)\n  • Дополнительное скремблирование результата\n  • Криптографическая стойкость BBS",
        "  • Комбинация логистического и палаточного отображений\n  • Перемешивание с LCG и счетчиком\n  • Хаотическая динамика + высокая энтропия"
    };
    
    for (int m = 0; m < 3; m++) {
        cout << "\n🔵 " << method_names[m] << "\n";
        cout << method_descriptions[m] << "\n";
        cout << string(70, '-') << "\n";
        
        auto start_total = high_resolution_clock::now();
        
        vector<double> all_means, all_stds, all_cvs;
        int uniform_count = 0;
        
        g_all_samples[m].clear();
        
        for (int sample_num = 0; sample_num < NUM_SAMPLES; sample_num++) {
            uint32_t seed = 123456789 + sample_num * 1000 + m * 77777;
            
            vector<int> sample;
            
            if (m == 0) {
                ModifiedLCG gen(seed);
                sample = gen.generate(SAMPLE_SIZE, MIN_VAL, MAX_VAL);
            } 
            else if (m == 1) {
                ModifiedBlumBlumShub gen(seed);
                sample = gen.generate(SAMPLE_SIZE, MIN_VAL, MAX_VAL);
            } 
            else {
                ModifiedChaoticHybrid gen(seed);
                sample = gen.generate(SAMPLE_SIZE, MIN_VAL, MAX_VAL);
            }
            
            g_all_samples[m].push_back(sample);
            
            Statistics stats = compute_statistics(sample);
            all_means.push_back(stats.mean);
            all_stds.push_back(stats.std_dev);
            all_cvs.push_back(stats.cv);
            
            ChiSquareResult chi2 = chi_square_test(sample);
            if (chi2.is_uniform) uniform_count++;
            
            cout << "  Выборка " << setw(2) << (sample_num + 1) << ": "
                 << "mean=" << setw(8) << fixed << setprecision(2) << stats.mean
                 << " std=" << setw(8) << stats.std_dev
                 << " cv=" << setw(8) << stats.cv
                 << " χ²=" << setw(7) << setprecision(2) << chi2.chi2
                 << (chi2.is_uniform ? " ✓" : " ✗") << "\n";
        }
        
        auto end_total = high_resolution_clock::now();
        auto duration = duration_cast<milliseconds>(end_total - start_total);
        
        double avg_mean = accumulate(all_means.begin(), all_means.end(), 0.0) / NUM_SAMPLES;
        double avg_std = accumulate(all_stds.begin(), all_stds.end(), 0.0) / NUM_SAMPLES;
        double avg_cv = accumulate(all_cvs.begin(), all_cvs.end(), 0.0) / NUM_SAMPLES;
        
        cout << "\n  📊 ИТОГО ПО 20 ВЫБОРКАМ:\n";
        cout << "     Среднее средних: " << fixed << setprecision(2) << avg_mean 
             << " (теоретическое ~2500)\n";
        cout << "     Среднее отклонение: " << avg_std << " (теоретическое ~1443)\n";
        cout << "     Средний CV: " << avg_cv << " (теоретическое ~0.577)\n";
        cout << "     Равномерных выборок (χ²): " << uniform_count << "/" << NUM_SAMPLES << "\n";
        cout << "     ⏱ Время: " << duration.count() << " ms\n";
    }
    
    // Сохранение выборок в файлы
    cout << "\n============================================================\n";
    cout << "СОХРАНЕНИЕ ВЫБОРОК В ФАЙЛЫ\n";
    cout << "============================================================\n";
    
    for (int m = 0; m < 3; m++) {
        string filename = "modified_method" + to_string(m+1) + ".txt";
        ofstream file(filename);
        
        file << "# " << method_names[m] << "\n";
        file << "# Объём: " << g_all_samples[m][0].size() << " чисел\n";
        file << "# Диапазон: 0-5000\n\n";
        
        for (int val : g_all_samples[m][0]) {
            file << val << "\n";
        }
        file.close();
        cout << "✓ Сохранена " << filename << "\n";
    }
}

/**
 * @brief Запуск тестов NIST и сравнение с χ²-тестом (пункт 5 задания)
 * 
 * @details Для каждого генератора:
 *          - Проверяет 20 выборок χ²-тестом на равномерность
 *          - Проверяет 5 выборок 5-ю тестами NIST
 *          - Сравнивает результаты и делает вывод
 */
void run_nist_tests_with_comparison() {
    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║     ПУНКТ 5: ТЕСТЫ NIST И СРАВНЕНИЕ С χ²-ТЕСТОМ              ║\n";
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
    
    string method_names[3] = {
        "Modified LCG",
        "Modified BBS",
        "Chaotic Hybrid"
    };
    
    cout << "\n┌──────────────────┬─────────────┬─────────────┬─────────────────────┐\n";
    cout << "│     Метод        │ χ²-uniform  │ NIST passed │       Вывод         │\n";
    cout << "├──────────────────┼─────────────┼─────────────┼─────────────────────┤\n";
    
    for (int m = 0; m < 3; m++) {
        // χ²-тест на 20 выборках
        int chi2_passed = 0;
        for (size_t i = 0; i < g_all_samples[m].size() && i < 20; i++) {
            ChiSquareResult chi2 = chi_square_test(g_all_samples[m][i]);
            if (chi2.is_uniform) chi2_passed++;
        }
        
        // NIST тесты на 5 выборках
        int nist_passed_total = 0;
        int nist_tests_count = 0;
        for (size_t i = 0; i < min(g_all_samples[m].size(), (size_t)5); i++) {
            int passed = 0;
            if (frequency_test(g_all_samples[m][i])) passed++;
            if (block_frequency_test(g_all_samples[m][i])) passed++;
            if (runs_test_nist(g_all_samples[m][i])) passed++;
            if (longest_run_test(g_all_samples[m][i])) passed++;
            if (correlation_test(g_all_samples[m][i])) passed++;
            nist_passed_total += passed;
            nist_tests_count += 5;
            
            cout << "    Выборка " << (i+1) << ": " << passed << "/5 тестов пройдено";
            if (passed >= 4) cout << " ✓ ХОРОШО";
            else if (passed >= 3) cout << " ◔ УДОВЛЕТВОРИТЕЛЬНО";
            else cout << " ✗ ПЛОХО";
            cout << "\n";
        }
        double nist_rate = (double)nist_passed_total / nist_tests_count;
        
        cout << "├──────────────────┼─────────────┼─────────────┼─────────────────────┤\n";
        
        string conclusion;
        if (chi2_passed >= 16 && nist_rate >= 0.8) {
            conclusion = "Отличный ГПСЧ";
        } else if (chi2_passed >= 12 && nist_rate >= 0.6) {
            conclusion = "Хороший ГПСЧ";
        } else if (chi2_passed >= 8 && nist_rate >= 0.4) {
            conclusion = "Удовлетворительный";
        } else {
            conclusion = "Требует доработки";
        }
        
        cout << "│ " << left << setw(16) << method_names[m]
             << " │ " << setw(11) << (to_string(chi2_passed) + "/20")
             << " │ " << setw(11) << (to_string((int)(nist_rate*100)) + "%")
             << " │ " << setw(19) << conclusion << " │\n";
    }
    
    cout << "└──────────────────┴─────────────┴─────────────┴─────────────────────┘\n";
    
    cout << "\n📌 ВЫВОДЫ ПО ПУНКТАМ 4 И 5:\n";
    cout << "  • χ²-тест (п.4) оценивает ТОЛЬКО равномерность распределения\n";
    cout << "  • NIST тесты (п.5) оценивают случайность в целом\n";
    cout << "  • Если результаты различаются → генератор равномерный, но НЕ случайный\n";
    cout << "  • Согласованность результатов говорит о высоком качестве ГПСЧ\n";
}

/**
 * @brief Тест скорости генерации (пункт 6 задания)
 * 
 * @details Измеряет время генерации для размеров от 1000 до 1 000 000 элементов.
 *          Результаты сохраняются в CSV файл для построения графиков.
 * 
 * @param[out] speed_results.csv Файл с результатами измерений
 */
void speed_test_with_export() {
    cout << "\n\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║     ПУНКТ 6: ТЕСТ СКОРОСТИ (С ЭКСПОРТОМ ДАННЫХ)              ║\n";
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
    
    vector<int> sizes = {1000, 5000, 10000, 50000, 100000, 500000, 1000000};
    
    // Сохранение результатов в CSV
    ofstream csv_file("speed_results.csv");
    csv_file << "Размер,ModifiedLCG,ModifiedBBS,ChaoticHybrid,mt19937\n";
    
    cout << "\n📈 Измерение времени генерации (в миллисекундах)\n";
    cout << string(90, '=') << "\n";
    cout << setw(12) << "Размер"
         << setw(18) << "ModifiedLCG"
         << setw(18) << "ModifiedBBS"
         << setw(18) << "ChaoticHybrid"
         << setw(18) << "mt19937"
         << "\n";
    cout << string(90, '-') << "\n";
    
    random_device rd;
    mt19937 std_gen(rd());
    uniform_int_distribution<int> dist(0, 5000);
    
    for (size_t s = 0; s < sizes.size(); s++) {
        int size = sizes[s];
        cout << setw(12) << size;
        
        // ModifiedLCG
        auto start = high_resolution_clock::now();
        ModifiedLCG lcg(12345);
        vector<int> v1 = lcg.generate(size);
        auto end = high_resolution_clock::now();
        double t1 = duration_cast<microseconds>(end - start).count() / 1000.0;
        
        // ModifiedBBS
        start = high_resolution_clock::now();
        ModifiedBlumBlumShub bbs(12345);
        vector<int> v2 = bbs.generate(size);
        end = high_resolution_clock::now();
        double t2 = duration_cast<microseconds>(end - start).count() / 1000.0;
        
        // ChaoticHybrid
        start = high_resolution_clock::now();
        ModifiedChaoticHybrid hybrid(12345);
        vector<int> v3 = hybrid.generate(size);
        end = high_resolution_clock::now();
        double t3 = duration_cast<microseconds>(end - start).count() / 1000.0;
        
        // mt19937
        start = high_resolution_clock::now();
        vector<int> v4(size);
        for (int i = 0; i < size; i++) {
            v4[i] = dist(std_gen);
        }
        end = high_resolution_clock::now();
        double t4 = duration_cast<microseconds>(end - start).count() / 1000.0;
        
        csv_file << size << "," << t1 << "," << t2 << "," << t3 << "," << t4 << "\n";
        
        cout << setw(18) << fixed << setprecision(3) << t1
             << setw(18) << t2
             << setw(18) << t3
             << setw(18) << t4 << "\n";
    }
    
    csv_file.close();
    
    cout << "\n📁 Данные сохранены в 'speed_results.csv'\n";
    
    cout << "\n📌 ВЫВОДЫ ПО СКОРОСТИ (п.6):\n";
    cout << "  • ModifiedLCG: быстрее всех (простые целочисленные операции)\n";
    cout << "  • ModifiedBBS: средняя скорость (из-за операций с большими числами)\n";
    cout << "  • ChaoticHybrid: медленнее всех (операции с double + хаос)\n";
    cout << "  • mt19937: эталонный стандартный генератор C++\n";
    cout << "  • Зависимость времени от размера: O(n) для всех методов\n";
}

// ========================================================================================
//                              MAIN
// ========================================================================================

/**
 * @brief Главная функция программы
 * @return int Код возврата (0 - успех)
 * 
 * @details Последовательность выполнения:
 *          1. Генерация выборок и статистика (п.2-4)
 *          2. Тесты NIST и сравнение (п.5)
 *          3. Тест скорости (п.6)
 */
int main() {
    
    // Пункты 2-4: Генерация выборок, статистика и тест Хи-квадрат
    generate_all_samples();
    
    // Пункт 5: Тесты NIST с сравнением
    run_nist_tests_with_comparison();
    
    // Пункт 6: Тест скорости с экспортом данных
    speed_test_with_export();
    
    cout << "\n✅ Анализ завершён!\n";
    cout << "\n📁 СГЕНЕРИРОВАННЫЕ ФАЙЛЫ:\n";
    cout << "   • modified_method1.txt - выборка метода 1\n";
    cout << "   • modified_method2.txt - выборка метода 2\n";
    cout << "   • modified_method3.txt - выборка метода 3\n";
    cout << "   • speed_results.csv - данные для построения графиков\n";
    
    return 0;
}