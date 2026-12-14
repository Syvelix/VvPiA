#include <iostream>
#include <format>
#include <string>

using std::format;

using std::cin, std::cout, std::getline, std::string;

int main()
{
    string title, genre, director;
    int duration{}, ageLimit{};
    bool hasMovie = false;

    while (true) {
        int choice{};
        cout << "\n=== Система управления кинотеатром ===\n"
                  << "1 - Добавить фильм\n2 - Показать фильм\n"
                  << "3 - Добавить сеанс\n4 - Показать расписание\n"
                  << "5 - Таблица стоимости билетов\n0 - Выход\nВыберите действие: ";
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Некорректный ввод.\n";
            continue;
        }
        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:
                cout << "Название фильма: ";
                getline(cin, title);
                if (title.empty()) {
                    cout << "Название не может быть пустым.\n";
                    break;
                }
                cout << "Жанр: ";
                getline(cin, genre);
                cout << "Режиссёр: ";
                getline(cin, director);
                cout << "Длительность (мин.): ";
                cin >> duration;
                if (cin.fail() || duration <= 0) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Некорректная длительность.\n";
                    break;
                }
                cout << "Возрастное ограничение: ";
                cin >> ageLimit;
                if (cin.fail() || ageLimit < 0 || ageLimit > 18) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Некорректное возрастное ограничение.\n";
                    break;
                }
                cin.ignore(10000, '\n');
                hasMovie = true;
                break;
            case 2:
                if (hasMovie) {
                    cout << format("{} ({}), режиссёр {}, {} мин., {}+\n", title, genre, director, duration, ageLimit);
                }
                else {
                    cout << "Сначала добавьте фильм.\n";
                }
                break;
            case 3: cout << "Добавление сеанса: функция в разработке.\n"; break;
            case 4: cout << "Расписание пока пусто.\n"; break;
            case 5: {
                int price{};
                cout << "Цена одного билета: ";
                cin >> price;
                if (cin.fail() || price <= 0) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Цена должна быть положительной.\n";
                    break;
                }
                for (int amount = 1; amount <= 10; ++amount) {
                    cout << format("{} мест: {} руб.\n", amount,
                                   static_cast<unsigned long long>(price) * amount);
                }
                cin.ignore(10000, '\n');
                break;
            }
            case 0: return 0;
            default: cout << "Нет такого пункта.\n"; break;
        }
    }
}
