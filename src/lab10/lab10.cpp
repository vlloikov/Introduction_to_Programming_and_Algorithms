#include <cstdlib>
#include <iostream>
#include <new>
#include <sstream>
#include <string>

const int ARRAY_CAPACITY = 100;

bool CheckOutput() {
  if (std::cout.flush()) {
    return true;
  }

  std::cerr << "Error: could not write program output.\n";
  return false;
}

bool ReadIntegers(const char* prompt, int values[], int count) {
  while (true) {
    std::cout << prompt;
    if (!CheckOutput()) {
      return false;
    }

    std::string line;
    if (!std::getline(std::cin, line)) {
      if (std::cin.eof() && !std::cin.bad()) {
        std::cerr << "Error: input ended before all values were entered.\n";
      } else {
        std::cerr << "Error: could not read the line.\n";
      }
      return false;
    }

    std::istringstream input(line);
    std::string token;
    int read = 0;

    while (read < count && (input >> token)) {
      std::istringstream number(token);
      if (!(number >> values[read]) || !number.eof()) {
        break;
      }
      ++read;
    }

    if (read == count && !(input >> token)) {
      return true;
    }

    std::cerr << "Error: enter exactly " << count
              << " integer value(s) on one line.\n";
  }
}

void setMax(int& a, int b) {
  if (b > a) {
    a = b;
  }
}

void swapXOR(int& a, int& b) {
  if (&a == &b) {
    return;
  }

  a ^= b;
  b ^= a;
  a ^= b;
}

bool RemoveDuplicates(int values[], int capacity, int& size) {
  if (size < 0 || size > capacity || (size > 0 && values == nullptr)) {
    return false;
  }

  // Check the order before changing the array.
  for (int i = 1; i < size; ++i) {
    if (values[i] < values[i - 1]) {
      return false;
    }
  }

  if (size == 0) {
    return true;
  }

  int writeIndex = 1;
  for (int readIndex = 1; readIndex < size; ++readIndex) {
    if (values[readIndex] != values[writeIndex - 1]) {
      values[writeIndex] = values[readIndex];
      ++writeIndex;
    }
  }

  size = writeIndex;
  return true;
}

bool RunBasic() {
  std::cout << "Basic level: set the maximum by reference\n";

  int values[2];
  if (!ReadIntegers("Enter a and b on one line: ", values, 2)) {
    return false;
  }

  setMax(values[0], values[1]);
  std::cout << "a = " << values[0] << ", b = " << values[1] << '\n';
  return true;
}

bool RunIntermediate() {
  std::cout << "\nIntermediate level: swap with XOR\n";

  int values[2];
  if (!ReadIntegers("Enter a and b on one line: ", values, 2)) {
    return false;
  }

  swapXOR(values[0], values[1]);
  std::cout << "a = " << values[0] << ", b = " << values[1] << '\n';
  return true;
}

bool RunAdvanced() {
  std::cout << "\nAdvanced level: remove duplicates in place\n";

  int size;
  while (true) {
    if (!ReadIntegers("Enter the array size (0 to 100): ", &size, 1)) {
      return false;
    }

    if (size >= 0 && size <= ARRAY_CAPACITY) {
      break;
    }

    std::cerr << "Error: array size must be in the range 0 to "
              << ARRAY_CAPACITY << ".\n";
  }

  int values[ARRAY_CAPACITY];
  while (true) {
    if (size > 0 &&
        !ReadIntegers("Enter the sorted array on one line: ", values, size)) {
      return false;
    }

    if (RemoveDuplicates(values, ARRAY_CAPACITY, size)) {
      break;
    }

    std::cerr << "Error: array values must be in nondecreasing order.\n";
  }

  std::cout << "New size: " << size << "\nUnique values:";
  for (int i = 0; i < size; ++i) {
    std::cout << ' ' << values[i];
  }
  if (size == 0) {
    std::cout << " (empty)";
  }
  std::cout << '\n';
  return true;
}

int main() {
  try {
    if (!RunBasic() || !RunIntermediate() || !RunAdvanced() ||
        !CheckOutput()) {
      return EXIT_FAILURE;
    }
  } catch (const std::bad_alloc&) {
    std::cerr << "Error: not enough memory to process the input.\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}