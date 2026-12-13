#include <iostream>
#include <string>

int main()
{
    std::string title;
    std::string genre;
    std::string director;
    unsigned duration{};
    unsigned ageLimit{};
    unsigned ticketPrice{};
    unsigned ticketCount{};

    std::cout << "Название фильма: ";
    std::getline(std::cin, title);
    std::cout << "Жанр: ";
    std::getline(std::cin, genre);
    std::cout << "Режиссёр: ";
    std::getline(std::cin, director);
    std::cout << "Длительность (мин.): ";
    std::cin >> duration;
    std::cout << "Возрастное ограничение: ";
    std::cin >> ageLimit;
    std::cout << "Цена билета: ";
    std::cin >> ticketPrice;
    std::cout << "Количество билетов: ";
    std::cin >> ticketCount;

    std::cout << "Фильм: " << title << " (" << genre << ")\n"
              << "Режиссёр: " << director << "\n"
              << "Длительность: " << duration << " мин.\n"
              << "Возрастное ограничение: " << ageLimit << "+\n"
              << "Стоимость: " << ticketPrice * ticketCount << " руб.\n";
    return 0;
}
