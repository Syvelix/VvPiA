#include <iostream>
#include <limits>
#include <string>

using std::string, std::getline, std::cin, std::cout;

int main()
{
    string title;
    string genre;
    string director;
    unsigned duration{};
    unsigned ageLimit{};
    unsigned ticketPrice{};
    unsigned ticketCount{};

    cout << "Название фильма: ";
    getline(cin, title);
    if (title.empty()) {
        cout << "Название фильма не может быть пустым.\n";
        return 1;
    }

    cout << "Жанр:\t";
    getline(cin, genre);
    cout << "Режиссёр:\t";
    getline(cin, director);

    cout << "Длительность (мин.):\t";
    cin >> duration;
    if (duration <= 0) {
        cout << "Длительность должна быть положительной.\n";
        return 1;
    }
    cout << "Возрастное ограничение:\t";
    cin >> ageLimit;
    if (ageLimit < 0 || ageLimit > 18) {
        cout << "Некорректное возрастное ограничение.\n";
        return 1;
    }
    cout << "Цена билета:\t";
    cin >> ticketPrice;
    if (ticketPrice <= 0) {
        cout << "Цена билета должна быть положительной.\n";
        return 1;
    }
    cout << "Количество билетов:\t";
    cin >> ticketCount;
    if (ticketCount <= 0) {
        cout << "Количество билетов должно быть положительным.\n";
        return 1;
    }

    cout << "Фильм: " << title << " (" << genre << ")\n"
              << "Режиссёр: " << director << "\n"
              << "Стоимость: " << ticketPrice * ticketCount << " руб.\n";
    return 0;
}
