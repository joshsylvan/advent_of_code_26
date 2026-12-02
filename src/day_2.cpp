#include "benchmark.hpp"
#include <array>

#include <cstddef>
#include <fstream>
#include <print>
#include <unordered_map>

static std::string get_program() {
  std::ifstream file("data/day2.txt");
  std::string line;
  std::getline(file, line);
  file.close();
  return line;
}

const size_t WAYPOINT_SIZE = 6;
const std::array<char, WAYPOINT_SIZE> WAYPOINTS = {'r', 'o', 'y',
                                                   'g', 'b', 'v'};

int get_distance(const std::string &program) {
  size_t position = 1;
  size_t start_position = 0;

  int distance_traveled = 0;
  for (char next_stop : program) {
    while (WAYPOINTS[(position % WAYPOINT_SIZE)] != next_stop) {
      ++position;
    }
    distance_traveled += position - start_position;
    start_position = position;
    ++position;
  }
  return distance_traveled;
}

int part_1(const std::string &program) { return get_distance(program); }

int part_2_hash(const std::string &program) {
  std::unordered_map<char, int> waypoint_counts;
  for (char waypoint : program) {
    waypoint_counts[waypoint] += 1;
  }

  std::string new_program;
  new_program.append(waypoint_counts['r'], 'r');
  for (size_t i = WAYPOINTS.size() - 1; i > 0; --i) {
    char waypoint = WAYPOINTS[i];
    if (waypoint_counts[waypoint] > 0) {
      new_program.append(waypoint_counts[waypoint], waypoint);
    }
  }
  return get_distance(new_program);
}
int part_2(const std::string &program) {
  std::array<int, WAYPOINT_SIZE> waypoint_counts = {0, 0, 0, 0, 0, 0};
  for (char waypoint : program) {
    switch (waypoint) {
    case 'r':
      waypoint_counts[0] += 1;
      break;
    case 'o':
      waypoint_counts[1] += 1;
      break;
    case 'y':
      waypoint_counts[2] += 1;
      break;
    case 'g':
      waypoint_counts[3] += 1;
      break;
    case 'b':
      waypoint_counts[4] += 1;
      break;
    case 'v':
      waypoint_counts[5] += 1;
      break;
    }
  }

  std::string new_program;
  new_program.append(waypoint_counts[0], 'r');
  for (size_t i = waypoint_counts.size() - 1; i > 0; --i) {
    if (waypoint_counts[i] > 0) {
      new_program.append(waypoint_counts[i], WAYPOINTS[i]);
    }
  }

  return get_distance(new_program);
}

int main() {
  std::string program = get_program();
  std::println("part 1: {}", part_1(program));
  std::println("part 2: {}", part_2(program));

  // After a small benchmark the 'dumb' approach was quicker than a using an
  // `unordered_map`
  BENCHMARK(part_2(program), "P2 switch");
  BENCHMARK(part_2_hash(program), "P2 hashmp");
}
