#include <iostream>
#include <format>
#include <string>
#include "Validator.hpp"

using std::format;

using std::cin, std::cout, std::getline, std::size_t, std::string;
using std::swap;

using valid::Validator;
using std::stoul;

bool readUnsigned(const string& prompt, unsigned& value, unsigned min, unsigned max)
{
    string input;
    cout << prompt;
    getline(cin, input);

    if (input.empty())
    {
        return false;
    }

    if (!Validator::is_unsigned(input))
    {
        return false;
    }

    unsigned parsed = static_cast<unsigned>(stoul(input));

    if (!Validator::is_in_range(parsed, min, max))
    {
        return false;
    }

    value = parsed;
    return true;
}


struct Movie {
    string title;
    string genre;
    string director;
    int duration{};
    int ageLimit{};
};

constexpr size_t MAX_MOVIES = 100;

void addMovie(Movie* movies, size_t& count, const size_t& capacity)
{
    if (count == capacity) {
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
    unsigned duration{};
    if (!readUnsigned("Длительность: ", duration, 1, 2147483647))
    {
        cout << "Некорректная длительность фильма.\n";
        return;
    }

    unsigned ageLimit{};
    if (!readUnsigned("Возрастное ограничение: ", ageLimit, 0, 18))
    {
        cout << "Некорректное возрастное ограничение.\n";
        return;
    }

    if (movie.title.empty())
    {
        cout << "Некорректные данные фильма.\n";
        return;
    }

    movie.duration = static_cast<int>(duration);
    movie.ageLimit = static_cast<int>(ageLimit);
    count++;
}

void showMovies(const Movie* movies, const size_t& count)
{
    size_t number = 1;
    for (const Movie* current = movies; current != movies + count; current++, number++)
        cout << format("{}. {} ({})\n", number, current->title, current->genre);
}

Movie* findMovie(Movie* movies, const size_t& count, const string& fragment)
{
    for (Movie* current = movies; current != movies + count; current++)
        if (current->title.find(fragment) != string::npos) {
            return current;
        }
    return nullptr;
}

void findMovieAndPrint(Movie* movies, const size_t& count)
{
    string fragment;
    cout << "Фрагмент названия: ";
    getline(cin, fragment);
    Movie* found = findMovie(movies, count, fragment);
    if (found != nullptr) {
        cout << format("{} ({})\n", found->title, found->genre);
    }
    else {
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

void bookSeat(bool (&seats)[5][8])
{
    unsigned row{};
    if (!readUnsigned("Ряд (1-5): ", row, 1, 5))
    {
        cout << "Такого места нет.\n";
        return;
    }

    unsigned col{};
    if (!readUnsigned("Место (1-8): ", col, 1, 8))
    {
        cout << "Такого места нет.\n";
        return;
    }
    if (seats[row - 1][col - 1])
    {
        cout << "Место уже занято.\n";
    }
    else {
        seats[row - 1][col - 1] = true;
        cout << "Место забронировано.\n";
    }
}

void swapMovies(Movie& lhs, Movie& rhs)
{
    swap(lhs.title, rhs.title);
    swap(lhs.genre, rhs.genre);
    swap(lhs.director, rhs.director);
    swap(lhs.duration, rhs.duration);
    swap(lhs.ageLimit, rhs.ageLimit);
}

void sortMovies(Movie* movies, const size_t& count)
{
    for (size_t i = 0; i < count; i++)
        for (size_t j = i + 1; j < count; j++)
            if (movies[j].title < movies[i].title) {
                swapMovies(movies[i], movies[j]);
            }
}

void expandMovies(Movie*& movies, size_t& capacity)
{
    const size_t newCapacity = capacity * 2;
    Movie* expanded = new Movie[newCapacity];
    for (size_t i = 0; i < capacity; i++) expanded[i] = movies[i];
    delete[] movies;
    movies = expanded;
    capacity = newCapacity;
}

int main()
{
    size_t capacity = 4;
    Movie* movies = new Movie[capacity];
    size_t movieCount = 0;
    bool seats[5][8]{};
    while (true) {
        unsigned choice{};
        cout << "\n=== Кинотеатр ===\n"
                  << "1 - Добавить фильм\n2 - Список фильмов\n3 - Поиск фильма\n"
                  << "4 - Свободные места\n5 - Забронировать место\n6 - Рассчитать стоимость билетов\n7 - Сортировать фильмы\n0 - Выход\nВыберите действие: ";
        if (!readUnsigned("", choice, 0, 7))
        {
            continue;
        }
        switch (choice) {
            case 1:
                if (movieCount == capacity) {
                    expandMovies(movies, capacity);
                }
                addMovie(movies, movieCount, capacity);
                break;
            case 2: showMovies(movies, movieCount); break;
            case 3: findMovieAndPrint(movies, movieCount); break;
            case 4: showSeats(seats); break;
            case 5: bookSeat(seats); break;
            case 6: {
                unsigned price{};
                if (!readUnsigned("Цена билета: ", price, 1, 2147483647))
                {
                    cout << "Цена должна быть положительной.\n";
                    break;
                }

                unsigned amount{};
                if (!readUnsigned("Количество билетов: ", amount, 1, 2147483647))
                {
                    cout << "Количество билетов должно быть положительным.\n";
                    break;
                }

                cout << format("Итого: {} руб.\n", static_cast<unsigned long long>(price) * static_cast<unsigned long long>(amount));
                break;
            }
            case 7: sortMovies(movies, movieCount); cout << "Список отсортирован.\n"; break;
            case 0: delete[] movies; return 0;
            default: cout << "Неизвестный пункт меню.\n";
        }
    }
}
