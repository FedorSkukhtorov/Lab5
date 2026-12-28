#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <numeric>
#include <random>
#include <ctime>
#include <limits>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

// ============================================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ВВОДА (устойчивость к ошибкам)
// ============================================================

int readInt(const char* prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Ошибка: число должно быть в диапазоне ["
                 << minVal << "; " << maxVal << "].\n";
        } else {
            cout << "Ошибка: введите целое число.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

double readDouble(const char* prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Ошибка: введите число.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void readLine(char* buffer, int maxLen, const char* prompt) {
    while (true) {
        cout << prompt;
        cin.getline(buffer, maxLen);
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: строка слишком длинная (макс. "
                 << maxLen - 1 << " символов).\n";
            continue;
        }
        return;
    }
}

string readString(const char* prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

// ============================================================
// ЗАДАЧА 1. Погодная станция (vector, map, try/catch)
// ============================================================

// Проверка температуры с выбросом исключения
double validateTemp(double t) {
    if (t < -60.0 || t > 60.0)
        throw out_of_range("Температура вне диапазона [-60; 60]");
    return t;
}

void task1() {
    const int DAYS = 7;
    int weeks = readInt("Введите количество недель (1-10): ", 1, 10);

    vector<vector<double>> temps(weeks, vector<double>(DAYS));
    mt19937 gen(static_cast<unsigned>(time(nullptr)));
    uniform_real_distribution<double> dist(-30.0, 35.0);

    // Заполнение случайными температурами с проверкой
    for (int w = 0; w < weeks; w++) {
        for (int d = 0; d < DAYS; d++) {
            double t = dist(gen);
            try {
                temps[w][d] = validateTemp(t);
            } catch (const exception& e) {
                cout << "Ошибка: " << e.what() << "\n";
                temps[w][d] = 0.0;
            }
        }
    }

    // Вывод таблицы
    cout << "\nТемпературы по неделям:\n";
    cout << "Неделя | " << "Пн    Вт    Ср    Чт    Пт    Сб    Вс\n";
    cout << "-------+---------------------------------------------\n";
    for (int w = 0; w < weeks; w++) {
        cout << setw(6) << w + 1 << " | ";
        for (int d = 0; d < DAYS; d++)
            cout << setw(6) << fixed << setprecision(1) << temps[w][d];
        cout << "\n";
    }

    // Средняя температура по неделям (map)
    map<string, double> avgByWeek;
    for (int w = 0; w < weeks; w++) {
        double sum = accumulate(temps[w].begin(), temps[w].end(), 0.0);
        avgByWeek["Неделя " + to_string(w + 1)] = sum / DAYS;
    }

    cout << "\nСредняя температура по неделям:\n";
    for (const auto& p : avgByWeek)
        cout << p.first << ": " << fixed << setprecision(2) << p.second << "\n";

    // Самая холодная и самая тёплая неделя через min_element / max_element
    auto minIt = min_element(avgByWeek.begin(), avgByWeek.end(),
        [](const auto& a, const auto& b) { return a.second < b.second; });
    auto maxIt = max_element(avgByWeek.begin(), avgByWeek.end(),
        [](const auto& a, const auto& b) { return a.second < b.second; });

    cout << "\nСамая холодная неделя: " << minIt->first
         << " (" << minIt->second << ")\n";
    cout << "Самая тёплая неделя: " << maxIt->first
         << " (" << maxIt->second << ")\n";

    // Сортировка температур на каждой неделе по возрастанию
    for (int w = 0; w < weeks; w++)
        sort(temps[w].begin(), temps[w].end());

    cout << "\nТемпературы после сортировки по возрастанию:\n";
    for (int w = 0; w < weeks; w++) {
        cout << "Неделя " << w + 1 << ": ";
        for (double t : temps[w])
            cout << fixed << setprecision(1) << t << " ";
        cout << "\n";
    }
}

// ============================================================
// ЗАДАЧА 2. Голосование за фильм (map)
// ============================================================

void task2() {
    // map: название фильма -> пара (сумма оценок, количество голосов)
    map<string, pair<int, int>> votes;
    int n = readInt("Сколько голосов ввести? (1-30): ", 1, 30);

    for (int i = 0; i < n; i++) {
        string film = readString("Название фильма: ");
        int score = readInt("Оценка (1-10): ", 1, 10);
        votes[film].first += score;
        votes[film].second += 1;
    }

    // Средний балл по каждому фильму
    map<string, double> avg;
    cout << "\nВсе фильмы с количеством голосов:\n";
    for (const auto& p : votes) {
        double a = static_cast<double>(p.second.first) / p.second.second;
        avg[p.first] = a;
        cout << "\"" << p.first << "\": " << p.second.second
             << " голос(ов), средний балл " << fixed << setprecision(2) << a << "\n";
    }

    // Копируем в vector<pair> и сортируем по убыванию среднего балла
    vector<pair<string, double>> sorted(avg.begin(), avg.end());
    sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b) { return a.second > b.second; });

    cout << "\nФильмы по средней оценке (от лучшего к худшему):\n";
    for (const auto& p : sorted)
        cout << p.first << " — " << fixed << setprecision(2) << p.second << "\n";

    // Топ-3 лучших и топ-3 худших
    int top = min(3, static_cast<int>(sorted.size()));
    cout << "\nТоп-3 лучших:\n";
    for (int i = 0; i < top; i++)
        cout << i + 1 << ". " << sorted[i].first << " — " << sorted[i].second << "\n";

    cout << "\nТоп-3 худших:\n";
    for (int i = 0; i < top; i++)
        cout << i + 1 << ". " << sorted[sorted.size() - 1 - i].first
             << " — " << sorted[sorted.size() - 1 - i].second << "\n";

    // Поиск фильма через find_if в отсортированном векторе
    string query = readString("Введите название фильма для поиска: ");
    auto it = find_if(sorted.begin(), sorted.end(),
        [&query](const auto& p) { return p.first == query; });
    if (it != sorted.end())
        cout << "Найден: " << it->first << " — " << it->second << "\n";
    else
        cout << "Фильм не найден.\n";
}

// ============================================================
// ЗАДАЧА 3. Музыкальный плейлист (vector<Struct>, лямбды)
// ============================================================

struct Track {
    string title;
    string artist;
    int duration; // секунды
    string genre;
};

void task3() {
    vector<Track> playlist;
    int n = readInt("Сколько треков добавить? (1-20): ", 1, 20);

    for (int i = 0; i < n; i++) {
        Track t;
        t.title = readString("Название трека: ");
        t.artist = readString("Исполнитель: ");
        t.duration = readInt("Длительность (секунды, 1-1200): ", 1, 1200);
        t.genre = readString("Жанр: ");
        playlist.push_back(t);
    }

    // Вывод всего плейлиста
    cout << "\nПлейлист:\n";
    for (const auto& t : playlist)
        cout << t.title << " — " << t.artist << " (" << t.duration
             << " с, " << t.genre << ")\n";

    // Сортировка по длительности (по возрастанию)
    vector<Track> byDuration = playlist;
    sort(byDuration.begin(), byDuration.end(),
        [](const Track& a, const Track& b) { return a.duration < b.duration; });
    cout << "\nОтсортировано по длительности:\n";
    for (const auto& t : byDuration)
        cout << t.title << " — " << t.duration << " с\n";

    // Сортировка по исполнителю (по алфавиту)
    vector<Track> byArtist = playlist;
    sort(byArtist.begin(), byArtist.end(),
        [](const Track& a, const Track& b) { return a.artist < b.artist; });
    cout << "\nОтсортировано по исполнителю:\n";
    for (const auto& t : byArtist)
        cout << t.artist << " — " << t.title << "\n";

    // Поиск трека по названию через find_if
    string query = readString("Введите название трека для поиска: ");
    auto it = find_if(playlist.begin(), playlist.end(),
        [&query](const Track& t) { return t.title == query; });
    if (it != playlist.end())
        cout << "Найден: " << it->title << " — " << it->artist << "\n";
    else
        cout << "Трек не найден.\n";

    // Треки длиннее 5 минут через count_if
    int longCount = count_if(playlist.begin(), playlist.end(),
        [](const Track& t) { return t.duration > 300; });
    cout << "Треков длиннее 5 минут: " << longCount << "\n";

    // Общая длительность в формате чч:мм:сс
    int totalSec = accumulate(playlist.begin(), playlist.end(), 0,
        [](int acc, const Track& t) { return acc + t.duration; });
    int h = totalSec / 3600;
    int m = (totalSec % 3600) / 60;
    int s = totalSec % 60;
    cout << "Общая длительность: " << setw(2) << setfill('0') << h << ":"
         << setw(2) << m << ":" << setw(2) << s << setfill(' ') << "\n";
}

// ============================================================
// ЗАДАЧА 4. Расписание поездов (vector<Struct>, map, try/catch)
// ============================================================

struct Train {
    int number;
    string from;
    string to;
    string time; // "чч:мм"
};

// Проверка корректности времени
bool isValidTime(const string& t) {
    if (t.size() != 5 || t[2] != ':') return false;
    for (int i = 0; i < 5; i++) {
        if (i == 2) continue;
        if (!isdigit(static_cast<unsigned char>(t[i]))) return false;
    }
    int hh = stoi(t.substr(0, 2));
    int mm = stoi(t.substr(3, 2));
    return (hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59);
}

void validateTime(const string& t) {
    if (!isValidTime(t))
        throw invalid_argument("Некорректное время (ожидается чч:мм)");
}

void task4() {
    vector<Train> trains;
    int n = readInt("Сколько поездов добавить? (1-20): ", 1, 20);

    for (int i = 0; i < n; i++) {
        Train tr;
        tr.number = readInt("Номер поезда (1-9999): ", 1, 9999);
        tr.from = readString("Станция отправления: ");
        tr.to = readString("Станция назначения: ");
        tr.time = readString("Время отправления (чч:мм): ");
        try {
            validateTime(tr.time);
            trains.push_back(tr);
        } catch (const exception& e) {
            cout << "Ошибка: " << e.what() << " — поезд не добавлен.\n";
            i--; // повторить ввод для этого поезда
        }
    }

    // Вывод расписания
    cout << "\nРасписание поездов:\n";
    for (const auto& t : trains)
        cout << "№" << t.number << " " << t.from << " -> " << t.to
             << " в " << t.time << "\n";

    // Сортировка по времени
    sort(trains.begin(), trains.end(),
        [](const Train& a, const Train& b) { return a.time < b.time; });
    cout << "\nОтсортировано по времени отправления:\n";
    for (const auto& t : trains)
        cout << t.time << " — №" << t.number << " " << t.from << " -> " << t.to << "\n";

    // Статистика по станциям назначения (map)
    map<string, int> toCount;
    for (const auto& t : trains)
        toCount[t.to]++;
    cout << "\nСтатистика по станциям назначения:\n";
    for (const auto& p : toCount)
        cout << p.first << ": " << p.second << " поезд(ов)\n";
}

// ============================================================
// ГЛАВНОЕ МЕНЮ
// ============================================================

void printMainMenu() {
    cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 5 ===\n";
    cout << "1. Погодная станция\n";
    cout << "2. Голосование за фильм\n";
    cout << "3. Музыкальный плейлист\n";
    cout << "4. Расписание поездов\n";
    cout << "0. Выход\n";
}

int main() {
    setlocale(LC_ALL, "rus");
    srand(static_cast<unsigned>(time(nullptr)));

    while (true) {
        printMainMenu();
        int choice = readInt("Выберите задачу: ", 0, 4);
        if (choice == 0) {
            cout << "Выход из программы.\n";
            break;
        }

        bool runAgain = true;
        while (runAgain) {
            switch (choice) {
                case 1: task1(); break;
                case 2: task2(); break;
                case 3: task3(); break;
                case 4: task4(); break;
            }

            cout << "\nЗадача завершена.\n";
            cout << "1. Выполнить задачу еще раз\n";
            cout << "2. Вернуться в главное меню\n";
            int action = readInt("Выберите действие: ", 1, 2);
            runAgain = (action == 1);
        }
    }
    return 0;
}