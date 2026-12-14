#include <iostream>
#include <format>
#include <string>
#include "Validator.hpp"
#include <utility>

using std::format;

using std::cin, std::clog, std::cout, std::getline, std::move;
using std::size_t, std::string;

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


class Movie {
    string title;
    string genre;
    string director;
    int duration{};
    int ageLimit{};

public:
    Movie() = default;
    Movie(string m_title, string m_genre, string m_director,
          int m_duration, int m_ageLimit)
        : title(move(m_title)), genre(move(m_genre)),
          director(move(m_director)), duration(m_duration), ageLimit(m_ageLimit) {}
    Movie(const Movie& other)
        : title(other.title), genre(other.genre), director(other.director),
          duration(other.duration), ageLimit(other.ageLimit) {}
    ~Movie()
    {
#ifdef DEBUG_OBJECT_LIFETIME
        clog << "Объект Movie уничтожен\n";
#endif
    }

    void read()
    {
        cout << "Название: ";
        getline(cin, title);
        cout << "Жанр: ";
        getline(cin, genre);
        cout << "Режиссёр: ";
        getline(cin, director);
        unsigned inputDuration{};
        if (!readUnsigned("Длительность: ", inputDuration, 1, 2147483647))
        {
            duration = 0;
            ageLimit = -1;
            return;
        }

        unsigned inputAgeLimit{};
        if (!readUnsigned("Возрастное ограничение: ", inputAgeLimit, 0, 18))
        {
            duration = 0;
            ageLimit = -1;
            return;
        }

        duration = static_cast<int>(inputDuration);
        ageLimit = static_cast<int>(inputAgeLimit);
    }

    void print() const
    {
        cout << format("{} ({}), режиссёр: {}, {} мин., {}+\n", title, genre, director, duration, ageLimit);
    }

    bool contains(const string& fragment) const
    {
        return title.find(fragment) != string::npos;
    }

    bool isValid() const
    {
        return !title.empty() && duration > 0 && ageLimit >= 0 && ageLimit <= 18;
    }

    const string& titleValue() const { return title; }
};

void addMovie(Movie* movies, size_t& count, const size_t& capacity)
{
    if (count == capacity) {
        cout << "Массив заполнен.\n";
        return;
    }
    Movie candidate;
    candidate.read();
    if (!candidate.isValid()) {
        cout << "Некорректные данные фильма.\n";
        return;
    }
    movies[count] = candidate;
    count++;
}

void showMovies(const Movie* movies, const size_t& count)
{
    for (size_t i = 0; i < count; i++) {
        cout << format("{}. ", i + 1);
        movies[i].print();
    }
}

Movie* findMovie(Movie* movies, const size_t& count, const string& fragment)
{
    for (Movie* current = movies; current != movies + count; current++)
        if (current->contains(fragment)) {
            return current;
        }
    return nullptr;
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

void sortMovies(Movie* movies, size_t count)
{
    for (size_t i = 0; i < count; i++)
        for (size_t j = i + 1; j < count; j++)
            if (movies[j].titleValue() < movies[i].titleValue()) {
                Movie temp = movies[i];
                movies[i] = movies[j];
                movies[j] = temp;
            }
}

int main()
{
    size_t capacity = 4;
    Movie* movies = new Movie[capacity];
    size_t movieCount = 0;
    bool seats[5][8]{};

    while (true) {
        unsigned choice{};
        cout << "\n=== Кинотеатр ===\n1 - Добавить фильм\n2 - Список фильмов\n"
                  << "3 - Поиск фильма\n4 - Свободные места\n5 - Забронировать место\n6 - Рассчитать стоимость билетов\n7 - Сортировать фильмы\n0 - Выход\nВыбор: ";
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
            case 3: {
                string fragment;
                cout << "Фрагмент названия: ";
                getline(cin, fragment);
                Movie* found = findMovie(movies, movieCount, fragment);
                if (found) {
                    found->print();
                }
                else {
                    cout << "Фильм не найден.\n";
                }
                break;
            }
            case 4:
                for (int row = 0; row < 5; row++) {
                    for (int col = 0; col < 8; col++) cout << (seats[row][col] ? "X " : "O ");
                    cout << '\n';
                }
                break;
            case 5: {
                unsigned row{};
                if (!readUnsigned("Ряд: ", row, 1, 5))
                {
                    cout << "Такого места нет.\n";
                    break;
                }

                unsigned col{};
                if (!readUnsigned("Место: ", col, 1, 8))
                {
                    cout << "Такого места нет.\n";
                    break;
                }

                if (seats[row - 1][col - 1]) {
                        cout << "Место занято.\n";
                    }
                    else {
                        seats[row - 1][col - 1] = true;
                        cout << "Место забронировано.\n";
                    }
                break;
            }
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
