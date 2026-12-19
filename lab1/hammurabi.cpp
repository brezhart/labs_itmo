#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>

std::mt19937 rnd(std::random_device{}());
const std::string save_file = "hammurabi.save";

int random_int(int low, int high) {
    return std::uniform_int_distribution<int>(low, high)(rnd);
}

struct City {
    int year = 1;
    int people = 100;
    int land = 1000;
    double grain = 2800;
    int price = 0;
    double hunger_sum = 0;
    int deaths = 0;
    int arrivals = 0;
    int yield = 0;
    int harvest = 0;
    int rats = 0;
    bool plague = false;
};

int read_number(const std::string &prompt, int limit) {
    while (true) {
        std::cout << prompt << " (0–" << limit << "): ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Ввод завершён.");
        }
        std::istringstream input(line);
        int value;
        std::string extra;
        if (input >> value && !(input >> extra) && value >= 0 && value <= limit) {
            return value;
        }
        std::cout << "Введите целое число в указанном диапазоне.\n";
    }
}

void save(const City &c) {
    std::string temp = save_file + ".tmp";
    std::ofstream out(temp);
    out << std::setprecision(17) << c.year << ' ' << c.people << ' ' << c.land << ' '
        << c.grain << ' ' << c.price << ' ' << c.hunger_sum << '\n'
        << c.deaths << ' ' << c.arrivals << ' ' << c.yield << ' '
        << c.harvest << ' ' << c.rats << ' ' << c.plague << '\n';
    out.close();
    if (!out) {
        throw std::runtime_error("Не удалось записать сохранение.");
    }
    std::filesystem::rename(temp, save_file);
}

City start_game() {
    City c;
    if (std::filesystem::exists(save_file) && read_number("0 — новая игра, 1 — продолжить", 1)) {
        std::ifstream in(save_file);
        if (!(in >> c.year >> c.people >> c.land >> c.grain >> c.price >> c.hunger_sum
                 >> c.deaths >> c.arrivals >> c.yield >> c.harvest >> c.rats >> c.plague)) {
            throw std::runtime_error("Не удалось прочитать сохранение.");
        }
    } else {
        c.price = random_int(17, 26);
    }
    return c;
}

void report(const City &c) {
    std::cout << "\nГод " << c.year << " из 10\n";
    if (c.year > 1) {
        std::cout << "Урожай: " << c.harvest << ", с акра: " << c.yield
             << ". Крысы съели: " << c.rats << ".\n";
        if (c.deaths > 0) {
            std::cout << "Умерли от голода: " << c.deaths << ".\n";
        }
        if (c.arrivals > 0) {
            std::cout << "Прибыли: " << c.arrivals << ".\n";
        }
        std::cout << (c.plague ? "Была чума.\n" : "Чумы не было.\n");
    }
    std::cout << "Жителей: " << c.people << ", земли: " << c.land
         << ", зерна: " << c.grain << ". Цена акра: " << c.price << ".\n";
}

bool play_year(City &c) {
    int bought = read_number("Сколько акров купить?", int(c.grain / c.price));
    c.land += bought;
    c.grain -= bought * c.price;

    int sold = read_number("Сколько акров продать?", c.land);
    c.land -= sold;
    c.grain += sold * c.price;

    int food = read_number("Сколько бушелей отдать на еду?", int(c.grain));
    c.grain -= food;
    int max_sown = std::min({c.land, 10 * c.people, int(2 * c.grain)});
    int sown = read_number("Сколько акров засеять?", max_sown);
    c.grain -= 0.5 * sown;

    c.yield = random_int(1, 6);
    c.harvest = sown * c.yield;
    c.grain += c.harvest;
    c.rats = random_int(0, int(c.grain * 7 / 100));
    c.grain -= c.rats;

    c.deaths = std::max(0, c.people - food / 20);
    c.hunger_sum += 100.0 * c.deaths / c.people;
    if (100 * c.deaths > 45 * c.people) {
        return false;
    }
    c.arrivals = std::clamp(int(c.deaths / 2.0 + (5 - c.yield) * c.grain / 600 + 1), 0, 50);
    c.people += c.arrivals - c.deaths;
    c.plague = random_int(1, 100) <= 15;
    if (c.plague) {
        c.people /= 2;
    }
    return true;
}

void result(const City &c) {
    double p = c.hunger_sum / 10;
    double l = double(c.land) / c.people;
    std::cout << "За 10 лет в среднем умерло от голода " << p << "% в год. "
         << "Акров на жителя: " << l << ".\n";
    if (p > 33 && l < 7) {
        std::cout << "Плохо. Народ изгнал вас из города.\n";
    } else if (p > 10 && l < 9) {
        std::cout << "Удовлетворительно. Народ вздохнул с облегчением.\n";
    } else if (p > 3 && l < 10) {
        std::cout << "Хорошо. Многие хотят снова видеть вас правителем.\n";
    } else {
        std::cout << "Отлично! Вы прекрасно управляли городом.\n";
    }
}

void solve() {
    City c = start_game();
    while (true) {
        report(c);
        if (read_number("0 — играть, 1 — сохранить и выйти", 1)) {
            save(c);
            std::cout << "Игра сохранена.\n";
            return;
        }
        int population_before = c.people;
        if (!play_year(c)) {
            std::cout << "Поражение. От голода умерли " << c.deaths << " из " << population_before << " жителей.\n";
            break;
        }
        if (c.people == 0) {
            std::cout << "Поражение. В городе не осталось жителей.\n";
            break;
        }
        if (c.year == 10) {
            result(c);
            break;
        }
        c.year++;
        c.price = random_int(17, 26);
    }
    std::filesystem::remove(save_file);
}

int main() {
    try {
        solve();
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
