#include <cstdlib>
#include <iostream>
#include <vector>

#include "test_manager.hpp"
#include "vector_tests.hpp"

#define YES 1
#define NO  0

void run_iterator_tests();

// ============================================================================
// TESTING VECTOR AS A CONTAINER OF INTEGERS
// ============================================================================

int main() {
  // Original values for later conference.
  std::vector<int> values_i{ 1, 2, 3, 4, 5 };
  std::vector<int> source_i{ 6, 7, 8, 9, 10 };
  std::cout << ">>> Testing out vector with integers.\n";
  run_regular_vector_tests(values_i, source_i);

  std::vector<std::string> values_s{ "1", "2", "3", "4", "5" };
  std::vector<std::string> source_s{ "6", "7", "8", "9", "10" };
  std::cout << ">>> Testing out vector with strings.\n";
  run_regular_vector_tests(values_s, source_s);

  std::cout << ">>> Testing out iterator operations on vector.\n";
  run_iterator_tests();

  return 1;
}
