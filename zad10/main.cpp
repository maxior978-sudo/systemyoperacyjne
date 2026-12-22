#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <cmath>
#include <cstdlib>
#include <iterator>
#include <functional>

#define LETTER_COUNT 26

struct context {
    std::string content;
    unsigned long count[LETTER_COUNT] = {0};
    double sumOfSquares = 0;
    std::mutex mutex;
};

void licz(context &ctx, size_t start, size_t koniec, bool sync) {
    unsigned long licznik[LETTER_COUNT] = {0};
    double suma = 0;

    for (size_t i = start; i < koniec; i++) {
        unsigned char c = ctx.content[i];
        suma += std::sqrt(c);

        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (c >= 'a' && c <= 'z') licznik[c - 'a']++;
    }

    if (sync) ctx.mutex.lock();

    for (int i = 0; i < LETTER_COUNT; i++)
        ctx.count[i] += licznik[i];

    ctx.sumOfSquares += suma;

    if (sync) ctx.mutex.unlock();
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Program działa\n";
        return 1;
    }

    int n = std::thread::hardware_concurrency();
    if (n == 0) n = 1;

    bool sync = true;

    for (int i = 2; i < argc; i++) {
        if (std::string(argv[i]) == "--no-sync")
            sync = false;
        else
            n = std::atoi(argv[i]);
    }

    if (n < 1) {
        std::cerr << "Nieprawidlowa liczba watkow\n";
        return 1;
    }

    std::ifstream file(argv[1], std::ios::binary);

    if (!file) {
        std::cerr << "Nie mozna otworzyc pliku: " << argv[1] << '\n';
        return 1;
    }

    context ctx;
    ctx.content.assign(std::istreambuf_iterator<char>(file), {});

    size_t r = ctx.content.size();
    std::vector<std::thread> watki;

    for (int i = 0; i < n; i++)
        watki.emplace_back(licz, std::ref(ctx),
                          r * i / n, r * (i + 1) / n, sync);

    for (auto &w : watki)
        w.join();

    for (int i = 0; i < LETTER_COUNT; i++)
        std::cout << char('a' + i) << ": " << ctx.count[i] << '\n';

    std::cout.precision(12);
    std::cout << "Suma pierwiastkow: " << ctx.sumOfSquares << '\n';

    return 0;
}