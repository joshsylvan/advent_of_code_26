// #include <algorithm>
// #include <array>
// #include <cstddef>
// #include <fstream>
// #include <limits>
// #include <print>
// #include <string>
// #include <unordered_map>
// #include <utility>
// #include <vector>

// std::vector<int> get_ids() {
//   std::ifstream file("data/day1.txt");
//   std::vector<int> ids;
//   std::string line;
//   while (std::getline(file, line)) {
//     ids.emplace_back(std::stoi(line));
//   }
//   file.close();
//   return ids;
// }

// int main2() {
//   std::unordered_map<int, int> id_count_map;
//   std::vector<int> unique_ids;
//   for (int value : get_ids()) {
//     if (id_count_map.contains(value)) {
//       id_count_map[value] += 1;
//     } else {
//       unique_ids.emplace_back(value);
//       id_count_map.emplace(value, 1);
//     }
//   }

//   auto sorting_fn = [&id_count_map](const int &a, const int &b) {
//     return id_count_map[a] < id_count_map[b];
//   };
//   std::ranges::sort(unique_ids, sorting_fn);
//   std::println("-> {}", unique_ids[0] * unique_ids[1] * unique_ids[2]);

//   return 0;
// }

// static void try_insert_in_leaderboard_part_1(
//     std::array<std::pair<int, int>, 3> &leader_board, int value, int count) {
//   // FIRST PLACE
//   if (leader_board[0].second < count) {
//     std::swap(leader_board[1], leader_board[2]);
//     std::swap(leader_board[0], leader_board[1]);
//     leader_board[0] = std::make_pair(value, count);
//   } else if (leader_board[1].second < count) { // SECOND PLACE
//     std::swap(leader_board[1], leader_board[2]);
//     leader_board[1] = std::make_pair(value, count);
//   } else if (leader_board[2].second < count) { // SECOND PLACE
//     leader_board[2] = std::make_pair(value, count);
//   }
// }

// static void try_insert_in_leaderboard_part_2(
//     std::array<std::pair<int, int>, 3> &leader_board, int value, int count) {
//   // FIRST PLACE
//   if (count < leader_board[0].second) {
//     std::swap(leader_board[1], leader_board[2]);
//     std::swap(leader_board[0], leader_board[1]);
//     leader_board[0] = std::make_pair(value, count);
//   } else if (count < leader_board[1].second) { // SECOND PLACE
//     std::swap(leader_board[1], leader_board[2]);
//     leader_board[1] = std::make_pair(value, count);
//   } else if (count < leader_board[2].second) { // SECOND PLACE
//     leader_board[2] = std::make_pair(value, count);
//   }
// }

// int main() {
//   // std::array<std::pair<int, int>, 3> top_values = {};
//   // PART 2
//   std::array<std::pair<int, int>, 3> top_values = {
//       std::make_pair(0, std::numeric_limits<int>::max()),
//       std::make_pair(0, std::numeric_limits<int>::max()),
//       std::make_pair(0, std::numeric_limits<int>::max()),
//   };

//   auto values = get_ids();
//   std::ranges::sort(values, [](const int &a, const int &b) { return a > b;
//   }); int cur = values[0]; int count = 0; for (auto value : values) {
//     if (cur != value) {
//       // try_insert_in_leaderboard_part_1(top_values, cur, count);
//       try_insert_in_leaderboard_part_2(top_values, cur, count);
//       count = 1;
//       cur = value;
//       continue;
//     }
//     ++count;
//   }

//   std::println("-> {}",
//                top_values[0].first * top_values[1].first *
//                top_values[2].first);

//   return 0;
// }