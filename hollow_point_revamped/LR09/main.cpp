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

constexpr size_t MAX_MOVIES = 100;

void addMovie(Movie* movies, size_t& count)
{
    if (count == MAX_MOVIES) {
        cout << "Массив заполнен.\n";
        return;
    }
    Movie& movie = movies[count];
    cout << "Название: ";
    getline(cin, movie.title);
    cout << "Жанр: ";
    getline(cin, movie.genre);
    cout << "Режиссёр: ";
    getline(cin, movie.director);
    cout << "Длительность: ";
    cin >> movie.duration;
    cout << "Возрастное ограничение: ";
    cin >> movie.ageLimit;
    if (cin.fail() || movie.title.empty() || movie.duration <= 0 ||
        movie.ageLimit < 0 || movie.ageLimit > 18) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Некорректные данные фильма.\n";
        return;
    }
    cin.ignore(10000, '\n');
    count++;
}

void showMovies(const Movie* movies, size_t count)
{
    for (size_t i = 0; i < count; i++)
        cout << format("{}. {} ({})\n", i + 1, movies[i].title, movies[i].genre);
}

void findMovie(const Movie* movies, size_t count)
{
    string fragment;
    cout << "Фрагмент названия: ";
    getline(cin, fragment);
    bool found = false;
    for (size_t i = 0; i < count; i++) {
        if (movies[i].title.find(fragment) != string::npos) {
            cout << format("{} ({})\n", movies[i].title, movies[i].genre);
            found = true;
        }
    }
    if (!found) {
        cout << "Фильм не найден.\n";
    }
}

void showSeats(const bool seats[5][8])
{
    cout << "    ";
    for (int col = 0; col < 8; col++) cout << format("{} ", col + 1);
    cout << '\n';
    for (int row = 0; row < 5; row++) {
        cout << format("{} | ", row + 1);
        for (int col = 0; col < 8; col++) cout << (seats[row][col] ? "X " : "O ");
        cout << '\n';
    }
}

void bookSeat(bool seats[5][8])
{
    int row{}, col{};
    cout << "Ряд (1-5): ";
    cin >> row;
    cout << "Место (1-8): ";
    cin >> col;
    if (cin.fail() || row < 1 || row > 5 || col < 1 || col > 8) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Такого места нет.\n";
        return;
    }
    cin.ignore(10000, '\n');
    if (seats[row - 1][col - 1])
    {
        cout << "Место уже занято.\n";
    }
    else {
        seats[row - 1][col - 1] = true;
        cout << "Место забронировано.\n";
    }
}

int main()
{
    Movie movies[MAX_MOVIES];
    size_t movieCount = 0;
    bool seats[5][8]{};
    while (true) {
        int choice{};
        cout << "\n=== Кинотеатр ===\n"
                  << "1 - Добавить фильм\n2 - Список фильмов\n3 - Поиск фильма\n"
                  << "4 - Свободные места\n5 - Забронировать место\n6 - Рассчитать стоимость билетов\n0 - Выход\nВыберите действие: ";
        cin >> choice;
        if (cin.fail()) {
            return 1;
        }
        cin.ignore(10000, '\n');
        switch (choice) {
            case 1: addMovie(movies, movieCount); break;
            case 2: showMovies(movies, movieCount); break;
            case 3: findMovie(movies, movieCount); break;
            case 4: showSeats(seats); break;
            case 5: bookSeat(seats); break;
            case 6: {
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
