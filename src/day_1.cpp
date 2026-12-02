#include <algorithm>
#include <cstddef>
#include <fstream>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

static std::vector<int> get_ids() {
  std::ifstream file("data/day1.txt");
  std::vector<int> ids;
  std::string line;
  while (std::getline(file, line)) {
    ids.emplace_back(std::stoi(line));
  }
  file.close();
  return ids;
}

static int part_1() {
  std::unordered_map<int, int> id_count_map;
  std::vector<int> unique_ids;
  for (int value : get_ids()) {
    if (id_count_map.contains(value)) {
      id_count_map[value] += 1;
    } else {
      unique_ids.emplace_back(value);
      id_count_map.emplace(value, 1);
    }
  }

  auto sorting_fn = [&id_count_map](const int &a, const int &b) {
    return id_count_map[a] > id_count_map[b];
  };
  std::ranges::sort(unique_ids, sorting_fn);
  return unique_ids[0] * unique_ids[1] * unique_ids[2];
}

static int part_2() {
  std::unordered_map<int, int> id_count_map;
  std::vector<int> unique_ids;
  for (int value : get_ids()) {
    if (id_count_map.contains(value)) {
      id_count_map[value] += 1;
    } else {
      unique_ids.emplace_back(value);
      id_count_map.emplace(value, 1);
    }
  }

  auto sorting_fn = [&id_count_map](const int &a, const int &b) {
    return id_count_map[a] < id_count_map[b];
  };
  std::ranges::sort(unique_ids, sorting_fn);
  return unique_ids[0] * unique_ids[1] * unique_ids[2];
}

int main() {
  std::println("Part 1 result -> {}", part_1());
  std::println("Part 2 result -> {}", part_2());
  return 0;
}
