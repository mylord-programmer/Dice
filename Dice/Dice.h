#ifndef DICE_H_
#define DICE_H_

#include <cassert>
#include <random>

struct Dice {
  int count;     // Количество костей одного типа.
  int sides;     // Количество граней каждой кости.
  int modifier;  // Прибавляется один раз ко всей группе.
};

// groups — массив спецификаций, group_count — количество групп.
inline int dice(const Dice* groups, int group_count) {
  // static: генератор создается один раз, а не для каждого броска.
  static std::mt19937 generator(std::random_device{}());
  int result = 0;
  for (int i = 0; i < group_count; ++i) {
    assert(groups[i].count > 0 && groups[i].sides > 0);
    std::uniform_int_distribution<int> distribution(1, groups[i].sides);
    for (int j = 0; j < groups[i].count; ++j) {
      result += distribution(generator);
    }
    result += groups[i].modifier;
  }
  return result;
}

#endif  // DICE_H_
