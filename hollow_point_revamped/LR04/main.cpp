#include <iostream>
#include <format>
#include <string>

using std::format;

using std::cin, std::cout, std::getline, std::string;

int main()
{
    string title, genre, director;
    int duration{}, ageLimit{}, price{}, ticketCount{};
    int choice{};

    cout << "=== Система управления кинотеатром ===\n"
              << "1 - Добавить фильм\n2 - Рассчитать стоимость билетов\n"
              << "3 - Добавить сеанс\n4 - Показать расписание\n0 - Выход\nВыберите действие: ";
    cin >> choice;
    if (cin.fail()) {
        cout << "Некорректный ввод.\n";
        return 1;
    }
    cin.ignore(10000, '\n');

    switch (choice) {
        case 1:
            cout << "Название фильма: ";
            getline(cin, title);
            if (title.empty()) {
                cout << "Название не может быть пустым.\n";
                return 1;
            }
            cout << "Жанр: ";
            getline(cin, genre);
            cout << "Режиссёр: ";
            getline(cin, director);
            cout << "Длительность (мин.): ";
            cin >> duration;
            if (cin.fail() || duration <= 0) {
                cout << "Некорректная длительность.\n";
                return 1;
            }
            cout << "Возрастное ограничение: ";
            cin >> ageLimit;
            if (cin.fail() || ageLimit < 0 || ageLimit > 18) {
                cout << "Некорректное возрастное ограничение.\n";
                return 1;
            }
            cout << format("Фильм добавлен: {} ({}), режиссёр {}, {} мин., {}+\n",
                           title, genre, director, duration, ageLimit);
            break;
        case 2:
            cout << "Цена билета: ";
            cin >> price;
            if (cin.fail() || price <= 0) {
                cout << "Цена должна быть положительной.\n";
                return 1;
            }
            cout << "Количество билетов: ";
            cin >> ticketCount;
            if (cin.fail() || ticketCount <= 0) {
                cout << "Количество должно быть положительным.\n";
                return 1;
            }
            cout << format("Итого: {} руб.\n", static_cast<unsigned long long>(price) * static_cast<unsigned long long>(ticketCount));
            break;
        case 3: cout << "Добавление сеанса: функция в разработке.\n"; break;
        case 4: cout << "Просмотр расписания: функция в разработке.\n"; break;
        case 0: cout << "Выход.\n"; break;
        default: cout << "Нет такого пункта.\n"; break;
    }
    return 0;
}
