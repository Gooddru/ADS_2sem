
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <string>
#include <sstream>
#include <cmath>

#include "red_black_tree.cpp"

int main() {
    // Create separate trees for each genre
    std::vector<std::string> genresTags = {"Биографии", "Комедии", "Ужасы", "Исторические", "Детские",
        "Приключения", "Короткометражки", "Анимация", "Мультфильмы",
        "Криминал", "Военные", "Фантастика", "Игры", "Семейные",
        "Документальные", "Драмы", "Спортивные", "Вестерны", "Музыкальные",
        "Фильмы-нуар", "Мелодрамы", "Реальное ТВ", "Триллеры", "Боевики",
        "Детективы", "Мюзиклы", "Фэнтези"};

    std::unordered_map<std::string, RBTree> genresTrees;
    for (const auto& genre : genresTags) {
        genresTrees[genre] = RBTree();
    }

    std::ifstream infile("data/films.csv");
    if (!infile.is_open()) {
        std::cerr << "Не удалось открыть файл data/films.csv.\n";
        return 1;
    }

    std::string line;
    std::getline(infile, line); // Header ignore

    while (std::getline(infile, line)) {
        if (line.empty())
            continue;

        std::istringstream iss(line);
        std::string film_name, ratingStr, genre;
        double rating;

        if (std::getline(iss, film_name, ';') &&
            std::getline(iss, ratingStr, ';') &&
            std::getline(iss, genre)) {

            genre.erase(std::remove(genre.begin(), genre.end(), '\r'), genre.end());
            size_t parsedLength = 0;
            try {
                rating = std::stod(ratingStr, &parsedLength);
            } catch (const std::invalid_argument &e) {
                std::cerr << "Некорректная оценка: " << ratingStr << " в строке: " << line << "\n";
                continue;
            } catch (const std::out_of_range &e) {
                std::cerr << "Оценка вне допустимого диапазона: " << ratingStr << "\n";
                continue;
            }
            if (parsedLength != ratingStr.size() || !std::isfinite(rating) || rating < 0 || rating > 10) {
                std::cerr << "Оценка должна быть числом от 0 до 10: " << ratingStr << "\n";
                continue;
            }

            const auto genreTree = genresTrees.find(genre);
            if (genreTree == genresTrees.end()) {
                std::cerr << "Неизвестный жанр: " << genre << "\n";
                continue;
            }
            genreTree->second.insert(film_name, rating);
        } else {
            std::cerr << "Некорректный формат строки: " << line << "\n";
        }
    }
    infile.close();

    // search films
    {
        Node* node = genresTrees.at("Анимация").search("Аладдин (1992)");
    if (node)
        std::cout << "Фильм «" << node->film_name << "» имеет среднюю оценку "
                  << node->avg_rating << "\n";
    else
        std::cout << "Фильм «Аладдин (1992)» не найден.\n";
    }
    {
        Node* node = genresTrees.at("Фантастика").search("Назад в будущее 2 (1989)");
    if (node)
        std::cout << "Фильм «" << node->film_name << "» имеет среднюю оценку "
                  << node->avg_rating << "\n";
    else
        std::cout << "Фильм «Назад в будущее 2 (1989)» не найден.\n";
    }
    {
        Node* node = genresTrees.at("Анимация").search("Шрек (2001)");
    if (node)
        std::cout << "Фильм «" << node->film_name << "» имеет среднюю оценку "
                  << node->avg_rating << "\n";
    else
        std::cout << "Фильм «Шрек (2001)» не найден.\n";
    }
    {
        Node* node = genresTrees.at("Мультфильмы").search("ВАЛЛ·И (2008)");
    if (node)
        std::cout << "Фильм «" << node->film_name << "» имеет среднюю оценку "
                  << node->avg_rating << "\n";
    else
        std::cout << "Фильм «ВАЛЛ·И (2008)» не найден.\n";
    }

    double target_rating = 8.5f;
    std::cout << "\nРекомендации для целевой оценки " << target_rating << ":\n";
    for (size_t i = 0; i < genresTrees.size(); i++) {
        std::string currentGenre = genresTags[i];
        Node* currentRec = genresTrees.at(currentGenre).recommend(target_rating);
        if (currentRec)
            std::cout << currentGenre << ": " << currentRec->film_name
                      << " (средняя оценка: " << currentRec->avg_rating << ")\n";
    }
    return 0;
}
