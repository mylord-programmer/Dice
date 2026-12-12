#include "Dice.h"

#include <fstream>
#include <iomanip>
#include <iostream>

namespace {
    constexpr int kTrials = 200000;
    constexpr int kMaxSum = 30;
    constexpr int kGroupCount = 6;

    bool CheckDice() {
        // d1 всегда дает 1. Так можно точно проверить подсчет модификаторов.
        Dice fixed[] = { { 2, 1, 3 },{ 3, 1, -2 } };
        if (dice(fixed, 2) != 6) {
            return false;
        }
        Dice mixed[] = { { 2, 6, 2 },{ 3, 10, 0 } };
        for (int i = 0; i < 10000; ++i) {
            int result = dice(mixed, 2);
            if (result < 7 || result > 44) {
                return false;
            }
        }
        return true;
    }

    bool MakeDistributions() {
        Dice groups[kGroupCount] = { { 1, 6, 0 },{ 2, 6, 0 },{ 3, 6, 0 },
                                   { 1, 10, 0 },{ 2, 10, 0 },{ 3, 10, 0 } };
        int frequencies[kGroupCount][kMaxSum + 1] = {};

        for (int group = 0; group < kGroupCount; ++group) {
            for (int trial = 0; trial < kTrials; ++trial) {
                // Бросаем кости одной группы и считаем, сколько раз выпала каждая сумма.
                int sum = dice(&groups[group], 1);
                ++frequencies[group][sum];
            }
        }

        std::ofstream file("dice_distributions.csv");
        if (!file) {
            std::cerr << "Cannot open dice_distributions.csv\n";
            return false;
        }
        file << "sum,1d6,2d6,3d6,1d10,2d10,3d10\n";
        file << std::fixed << std::setprecision(8);
        for (int sum = 1; sum <= kMaxSum; ++sum) {
            file << sum;
            for (int group = 0; group < kGroupCount; ++group) {
                file << ',';
                // Пустая ячейка, если такая сумма невозможна для данной группы.
                if (sum >= groups[group].count &&
                    sum <= groups[group].count * groups[group].sides) {
                    double probability = static_cast<double>(frequencies[group][sum]) /
                        kTrials;
                    file << probability;
                }
            }
            file << '\n';
        }
        if (!file) {
            std::cerr << "Cannot write distributions\n";
            return false;
        }
        std::cout << "Saved dice_distributions.csv (" << kTrials
            << " trials per distribution)\n";
        return true;
    }
}  // namespace

int main() {
    if (!CheckDice()) {
        std::cerr << "Dice check failed\n";
        return 1;
    }
    std::cout << "Dice checks passed\n";
    Dice mixed[] = { { 2, 6, 2 },{ 3, 10, 0 } };
    std::cout << "2d6+2,3d10: " << dice(mixed, 2) << '\n';
    return MakeDistributions() ? 0 : 1;
}

