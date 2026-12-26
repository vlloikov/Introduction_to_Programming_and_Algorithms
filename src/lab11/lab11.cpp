#include <cstdlib>
#include <iostream>
#include <limits>
#include <new>
#include <sstream>
#include <stdexcept>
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

struct Point {
  int x;
  int y;
};

bool isEven(int* ptr) {
  if (ptr == nullptr) {
    throw std::invalid_argument("isEven requires a number.");
  }

  return *ptr % 2 == 0;
}

int range(int* arr, int size) {
  if (arr == nullptr || size <= 0) {
    throw std::invalid_argument("range requires a non-empty array.");
  }

  int minimum = *arr;
  int maximum = *arr;
  const int* const end = arr + size;

  // end points one past the last element and is used only as a boundary.
  for (const int* current = arr + 1; current != end; ++current) {
    const int value = *current;
    if (value < minimum) {
      minimum = value;
    }
    if (value > maximum) {
      maximum = value;
    }
  }

  // Check before subtraction when the minimum is negative.
  if (minimum < 0 && maximum > std::numeric_limits<int>::max() + minimum) {
    throw std::overflow_error("The range does not fit in int.");
  }

  return maximum - minimum;
}

void setCoordinates(Point* point, int x, int y) {
  if (point == nullptr) {
    throw std::invalid_argument("setCoordinates requires a point.");
  }

  point->x = x;
  point->y = y;
}

bool RunBasic() {
  std::cout << "Basic level: check whether a number is even\n";

  int value;
  if (!ReadIntegers("Enter one integer: ", &value, 1)) {
    return false;
  }

  std::cout << value << (isEven(&value) ? " is even.\n" : " is odd.\n");
  return true;
}

bool RunIntermediate() {
  std::cout << "\nIntermediate level: find the range of an array\n";

  int size;
  while (true) {
    if (!ReadIntegers("Enter the array size (1 to 100): ", &size, 1)) {
      return false;
    }

    if (size >= 1 && size <= ARRAY_CAPACITY) {
      break;
    }

    std::cerr << "Error: array size must be from 1 to "
              << ARRAY_CAPACITY << ".\n";
  }

  int values[ARRAY_CAPACITY];
  while (true) {
    if (!ReadIntegers("Enter the array on one line: ", values, size)) {
      return false;
    }

    try {
      const int result = range(values, size);
      std::cout << "Range: " << result << '\n';
      return true;
    } catch (const std::overflow_error& error) {
      std::cerr << "Error: " << error.what() << " Enter the array again.\n";
    }
  }
}

bool RunAdvanced() {
  std::cout << "\nAdvanced level: change the coordinates of a point\n";

  int coordinates[2];
  if (!ReadIntegers("Enter the initial x and y: ", coordinates, 2)) {
    return false;
  }

  Point point{coordinates[0], coordinates[1]};
  if (!ReadIntegers("Enter the new x and y: ", coordinates, 2)) {
    return false;
  }

  std::cout << "Before: (" << point.x << ", " << point.y << ")\n";
  setCoordinates(&point, coordinates[0], coordinates[1]);
  std::cout << "After: (" << point.x << ", " << point.y << ")\n";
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
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
