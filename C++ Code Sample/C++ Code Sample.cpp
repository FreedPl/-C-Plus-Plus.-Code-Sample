#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <cmath>
#include <memory>  
#include <stdexcept>
#include <sstream>
#include <fstream>     
#include <array>
#include <utility>
#include <numeric>     
#include <cstdlib>    
#include <ctime>   

// Глобальні константи
namespace constants {
    constexpr double PI = 3.14159265358979323846;
    constexpr size_t MAX_SIZE = 1000;
    const std::string CONFIG_FILEPATH = "data.txt";
}

// Структура для зберігання даних користувача
struct User {
    std::string name;
    int age;
    std::string city;
};

// Базовий клас. Віртуальний деструктор потрібен, щоб уникнути витоків пам'яті
// при видаленні об'єктів-нащадків через Base* вказівник.
class Base {
public:
    virtual ~Base() = default;

    // Всі класи-нащадки повинні мати цю функцію
    virtual void run() const {
        std::cout << "Base class logic executed.\n";
    }
};

class Derived : public Base {
public:
    // Деструктор викличеться коректно
    ~Derived() override {}

    void run() const override {
        std::cout << "Derived class logic executed.\n";
    }
};

// Фабрика для створення об'єктів. std::unique_ptr сам почистить пам'ять, коли об'єкт не потрібен.
std::unique_ptr<Base> create_object() {
    if (std::rand() % 2) {
        return std::make_unique<Base>();
    }
    else {
        return std::make_unique<Derived>();
    }
}

// Рахує суму всіх чисел у векторі.
int calculate_sum(const std::vector<int>& data) {
    // std::accumulate — це просто короткий спосіб порахувати суму.
    return std::accumulate(data.begin(), data.end(), 0);
}

// Обчислює квадрат числа.
template<typename T>
T square(T x) {
    return x * x;
}

// Виводить повідомлення з позначкою [LOG].
template<typename T>
void log_message(const T& message) {
    std::cout << "[LOG] " << message << "\n";
}

// Парсить конфігураційний файл, використовуючи сучасні та безпечні I/O.
// Формат: ключ=значення,ключ2=значення2
void parse_config(const std::string& filepath, std::map<std::string, std::string>& out_config) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        log_message("Warning: Could not open config file: " + filepath);
        // Дефолтні значення, якщо файл не знайдено
        out_config["mode"] = "x";
        out_config["retry"] = "3";
        return;
    }

    std::string content;
    std::stringstream buffer;
    buffer << file.rdbuf();
    content = buffer.str();

    // Замінюємо коми на пробіли для спрощення парсингу
    std::replace(content.begin(), content.end(), ',', ' ');
    std::stringstream ss(content);
    std::string segment;

    while (ss >> segment) {
        size_t eq_pos = segment.find('=');
        if (eq_pos != std::string::npos) {
            std::string key = segment.substr(0, eq_pos);
            std::string value = segment.substr(eq_pos + 1);
            out_config[key] = value;
        }
    }
}

// Додає два числа до вектора та підносить усі елементи до квадрату.
std::vector<int> process_vector(int x, int y, std::vector<int> initial_data = {}) {
    initial_data.push_back(x);
    initial_data.push_back(y);
    // std::transform застосовує функцію square до кожного елементу
    std::transform(initial_data.begin(), initial_data.end(), initial_data.begin(),
        [](int val) { return square(val); });
    return initial_data;
}

// Форматує дані користувача у рядок.
std::string format_user_info(const User& u) {
    return u.name + " - age: " + std::to_string(u.age) + " - city: " + u.city;
}

int main(int argc, char** argv) {
    // Ініціалізація генератора випадкових чисел
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    std::cout << "Application started.\n";

    // 1. Ініціалізація даних.
    constexpr size_t ARRAY_SIZE = 10;
    const std::array<int, ARRAY_SIZE> static_data = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    std::vector<int> v1(static_data.begin(), static_data.end());
    std::vector<int> v2(static_data.begin(), static_data.end());

    try {
        // 2. Обчислюємо суму.
        int total_sum = calculate_sum(v1);
        log_message("Calculated sum of vector v1: " + std::to_string(total_sum));

        // 3. Створюємо об'єкт (Base або Derived). unique_ptr сам видалить його.
        std::unique_ptr<Base> obj = create_object();
        obj->run();

        // 4. Обробка векторів.
        auto processed_vec_a = process_vector(1, 2);
        auto processed_vec_b = process_vector(3, 4);

        // 5. Сортування. Використовуємо стандартну функцію std::sort.
        std::sort(v1.begin(), v1.end(), std::greater<int>()); // Спадання
        std::sort(v2.begin(), v2.end());                       // Зростання
        log_message("v1 sorted descending, v2 sorted ascending.");

        // 6. Завантажуємо конфігурацію.
        std::map<std::string, std::string> config;
        parse_config(constants::CONFIG_FILEPATH, config);

        std::string mode = (argc > 1 ? argv[1] : config["mode"]);

        // Перевіряємо, чи є ключ "mode"
        if (config.count("mode")) {
            std::cout << "\nConfiguration Loaded:\n";
            std::cout << "  MODE: " << mode << "\n";
            std::cout << "  TOTAL SUM: " << total_sum << "\n";
            std::cout << "  PI: " << constants::PI << "\n";
        }
        else {
            std::cout << "Error: Mode not found in configuration.\n";
        }

        // 7. Приклад форматування користувача
        User test_user = { "Alice", 30, "Kyiv" };
        log_message("User Info: " + format_user_info(test_user));

        // 8. Тест функції square
        int a = 3;
        int result = square(a + 1); // Буде (3+1)*(3+1) = 16
        std::cout << "Square(a+1) correctly calculated: " << result << "\n";


    }
    catch (const std::exception& e) {
        // Ловимо тільки стандартні помилки
        std::cerr << "An unexpected error occurred: " << e.what() << "\n";
        return 1;
    }
    catch (...) {
        std::cerr << "An unknown error occurred.\n";
        return 1;
    }

    std::cout << "\nApplication execution finished successfully.\n";
    return 0;
}