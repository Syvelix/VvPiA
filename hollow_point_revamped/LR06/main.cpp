#include <iostream>
#include <format>
#include <string>

using std::format;

using std::cin, std::cout, std::getline, std::size_t, std::string;

struct Movie {
    string title;
    string genre;
    string director;
    int duration{};
    int ageLimit{};
};

int main()
{
    Movie movies[100];
    size_t movieCount = 0;

    while (true) {
        int choice{};
        cout << "\n=== Кинотеатр ===\n"
                  << "1 - Добавить фильм\n"
                  << "2 - Список фильмов\n"
                  << "3 - Найти фильм\n"
                  << "4 - Рассчитать стоимость билетов\n"
                  << "0 - Выход\nВыберите действие: ";
        cin >> choice;
        if (cin.fail()) {
            return 1;
        }
        cin.ignore(10000, '\n');

        switch (choice) {
            case 1: {
                if (movieCount == 100) {
                    cout << "Массив фильмов заполнен.\n";
                    break;
                }
                Movie& movie = movies[movieCount];
                cout << "Название: ";
                getline(cin, movie.title);
                cout << "Жанр: ";
                getline(cin, movie.genre);
                cout << "Режиссёр: ";
                getline(cin, movie.director);
                cout << "Длительность (мин.): ";
                cin >> movie.duration;
                cout << "Возрастное ограничение: ";
                cin >> movie.ageLimit;
                if (cin.fail() || movie.title.empty() || movie.duration <= 0 ||
                    movie.ageLimit < 0 || movie.ageLimit > 18) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Некорректные данные фильма.\n";
                    break;
                }
                cin.ignore(10000, '\n');
                ++movieCount;
                break;
            }
            case 2:
                for (size_t i = 0; i < movieCount; ++i)
                    cout << format("{}. {} ({})\n", i + 1, movies[i].title, movies[i].genre);
                break;
            case 3: {
                string title;
                cout << "Название фильма: ";
                getline(cin, title);
                bool found = false;
                for (size_t i = 0; i < movieCount; ++i) {
                    if (movies[i].title == title) {
                        cout << format("Найден фильм: {}\n", movies[i].title);
                        found = true;
                    }
                }
                if (!found) {
                    cout << "Фильм не найден.\n";
                }
                break;
            }
            case 4: {
                int price{}, amount{};
                cout << "Цена билета: ";
                cin >> price;
                if (cin.fail() || price <= 0) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Цена должна быть положительной.\n";
                    break;
                }
                cout << "Количество билетов: ";
                cin >> amount;
                if (cin.fail() || amount <= 0) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Количество билетов должно быть положительным.\n";
                    break;
                }
                cin.ignore(10000, '\n');
                cout << format("Итого: {} руб.\n", static_cast<unsigned long long>(price) * static_cast<unsigned long long>(amount));
                break;
            }
            case 0: return 0;
            default: cout << "Нет такого пункта.\n";
        }
    }
}
