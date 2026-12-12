#include "pch.h"
#include "../Dice/Dice.h"
#include <gtest/gtest.h>

namespace {
    constexpr int kTrials = 1000;
}  // namespace

// Одногранная кость всегда дает 1.
TEST(DiceTest, OneSidedDie) {
    Dice group = { 1, 1, 0 };
    EXPECT_EQ(dice(&group, 1), 1);
}

// Проверяем, что учитываются все кости одной группы.
TEST(DiceTest, MultipleDice) {
    Dice group = { 5, 1, 0 };
    EXPECT_EQ(dice(&group, 1), 5);
}

// Модификатор прибавляется один раз ко всей группе.
TEST(DiceTest, PositiveModifier) {
    Dice group = { 3, 1, 5 };
    EXPECT_EQ(dice(&group, 1), 8);
}

// Результат с отрицательным модификатором может быть отрицательным.
TEST(DiceTest, NegativeModifier) {
    Dice group = { 2, 1, -5 };
    EXPECT_EQ(dice(&group, 1), -3);
}

// Складываем результаты нескольких групп с разными модификаторами.
TEST(DiceTest, MultipleGroups) {
    Dice groups[] = { { 2, 1, 3 },{ 3, 1, -2 },{ 1, 1, 0 } };
    EXPECT_EQ(dice(groups, 3), 7);
}

// Проверяем диапазоны всех шести распределений из задания.
TEST(DiceTest, DistributionRanges) {
    Dice groups[] = { { 1, 6, 0 },{ 2, 6, 0 },{ 3, 6, 0 },
                     { 1, 10, 0 },{ 2, 10, 0 },{ 3, 10, 0 } };
    for (const Dice& group : groups) {
        for (int i = 0; i < kTrials; ++i) {
            int result = dice(&group, 1);
            EXPECT_GE(result, group.count);
            EXPECT_LE(result, group.count * group.sides);
        }
    }
}

// Пример из задания: 2d6+2,3d10. Минимум 7, максимум 44.
TEST(DiceTest, MixedDice) {
    Dice groups[] = { { 2, 6, 2 },{ 3, 10, 0 } };
    for (int i = 0; i < kTrials; ++i) {
        int result = dice(groups, 2);
        EXPECT_GE(result, 7);
        EXPECT_LE(result, 44);
    }
}

// Проверяем, что отрицательный модификатор сдвигает весь диапазон.
TEST(DiceTest, ModifiedRange) {
    Dice group = { 2, 6, -3 };
    for (int i = 0; i < kTrials; ++i) {
        int result = dice(&group, 1);
        EXPECT_GE(result, -1);
        EXPECT_LE(result, 9);
    }
}
