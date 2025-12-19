#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm> 
#include<string>
#include<windows.h>

using namespace std;

struct Film {
    string name;
    int year;
    string country;
    vector<int> rating;
    double average_rating;
};

void count_average_rating(Film& film) {
    double sum = 0.0;
    int n = film.rating.size();
    for (int i = 0; i < n; i++)
        sum += film.rating[i];
    film.average_rating = sum / n;
}

void delete_film(vector<Film>& films, int position)
{
    films.erase(films.begin() + position - 1);
}

void print(Film& film)
{
    cout << "=== Фильм =======" << endl;
    cout << film.name << endl;
    cout << film.year << endl;
    cout << film.country << endl;
    cout << film.average_rating << endl;
}

void print(vector<Film>& films)
{
    cout << endl << "> Список фильмов <" << endl;
    for (int i = 0; i < films.size(); i++)
        print(films[i]);
}

void searchFilmByCountry(vector<Film>& films, string country)
{
    cout << endl << ">>>> Фильмы <<<<" << endl;
    cout << "Страна: " << country << endl;
    for (int i = 0; i < films.size(); i++)
        if (films[i].country.find(country) != string::npos) {
            print(films[i]);
        }
}

bool compareByNameAscending(const Film& a, const Film& b) { return a.name < b.name; }
bool compareByNameDescending(const Film& a, const Film& b) { return a.name > b.name; }
bool compareByYear(const Film& a, const Film& b) { return a.year < b.year; }
bool compareByCountry(const Film& a, const Film& b) { return a.country < b.country; }
bool compareByAverageRatingAscending(const Film& a, const Film& b) { return a.average_rating < b.average_rating; }
bool compareByAverageRatingDescending(const Film& a, const Film& b) { return a.average_rating > b.average_rating; }

Film inputFilm() {
    Film film;
    cout << "Введите название фильма: ";
    getline(cin, film.name);

    cout << "Введите год выхода: ";
    cin >> film.year;
    cin.ignore();

    cout << "Введите страну производства: ";
    getline(cin, film.country);

    film.rating.resize(5);
    cout << "Введите 5 оценок через пробел: ";
    for (int i = 0; i < 5; i++)
        cin >> film.rating[i];
    cin.ignore();

    count_average_rating(film);
    return film;
}

void sortMenu(vector<Film>& films) {
    cout << "\nВыберите сортировку:\n"
        << "1. Название A-Z\n"
        << "2. Название Z-A\n"
        << "3. Год\n"
        << "4. Страна\n"
        << "5. Средняя оценка 1-10\n"
        << "6. Средняя оценка 10-1\n"
        << "Выберите действие: ";

    int choice;
    cin >> choice;
    cin.ignore();

    switch (choice) {
    case 1:
        sort(films.begin(), films.end(), compareByNameAscending);
        break;
    case 2:
        sort(films.begin(), films.end(), compareByNameDescending);
        break;
    case 3:
        sort(films.begin(), films.end(), compareByYear);
        break;
    case 4:
        sort(films.begin(), films.end(), compareByCountry);
        break;
    case 5:
        sort(films.begin(), films.end(), compareByAverageRatingAscending);
        break;
    case 6:
        sort(films.begin(), films.end(), compareByAverageRatingDescending);
        break;
    default:
        cout << "Некорректный выбор." << endl;
        return;
    }
    cout << "Фильмы отсортированы." << endl;
    print(films);
}

int main()
{
    setlocale(LC_ALL, "rus");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Film film1 = { "Интерстеллар", 2014, "США", {8,9,9,9,9}, 0 }; count_average_rating(film1);
    Film film2 = { "1+1", 2011, "Франция", {8,9,8,9,8}, 0 }; count_average_rating(film2);
    Film film3 = { "Побег из Шоушенка", 1994, "США", {8,9,7,9,8}, 0 }; count_average_rating(film3);
    Film film4 = { "Джентельмены", 2019, "США", {8,9,8,8,7}, 0 }; count_average_rating(film4);
    Film film5 = { "Унесенные призраками", 2001, "Япония", {6,7,8,8,9}, 0 }; count_average_rating(film5);

    vector<Film> films = { film1, film2, film3, film4, film5 };

    while (true) {
        cout << "\nМеню:\n"
            << "1. Показать все фильмы\n"
            << "2. Добавить фильм\n"
            << "3. Удалить фильм\n"
            << "4. Поиск фильма по стране\n"
            << "5. Сортировка фильмов\n"
            << "6. Выход\n"
            << "Выберите действие: ";

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: print(films); break;
        case 2: { Film newFilm = inputFilm(); films.push_back(newFilm); break; }
        case 3: {
            int position;
            cout << "Введите номер фильма для удаления (1-" << films.size() << "): ";
            cin >> position; cin.ignore();
            if (position >= 1 && position <= films.size())
                delete_film(films, position);
            else
                cout << "Некорректная позиция." << endl;
            break;
        }
        case 4: {
            string country;
            cout << "Введите часть страны для поиска: ";
            getline(cin, country);
            searchFilmByCountry(films, country);
            break;
        }
        case 5:
            sortMenu(films);
            break;
        case 6:
            return 0;
        default:
            cout << "Некорректный выбор." << endl;
        }
    }

    return 0;
}
