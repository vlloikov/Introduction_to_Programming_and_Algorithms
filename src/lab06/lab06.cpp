#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>

void InitializeRandomGenerator() {
  const std::time_t now = std::time(nullptr);
  if (now == static_cast<std::time_t>(-1)) {
    std::cerr << "Warning: system time is unavailable; using a fixed seed.\n";
    const unsigned FALLBACK_SEED = 0;
    std::srand(FALLBACK_SEED);
    return;
  }

  std::srand(static_cast<unsigned>(now));
}

int RandomNumber(int minValue, int maxValue) {
  return minValue + std::rand() % (maxValue - minValue + 1);
}

void RunBasic() {
  const int SIZE = 10;
  int numbers[SIZE];
  int belowThirty = 0;

  std::cout << "Basic level: count values below 30\n";
  std::cout << "Array: ";

  // Fill the array, show its values, and count values below 30.
  for (int i = 0; i < SIZE; ++i) {
    numbers[i] = RandomNumber(10, 99);
    std::cout << std::setw(4) << numbers[i];
    if (numbers[i] < 30) {
      ++belowThirty;
    }
  }

  std::cout << "\nCount below 30: " << belowThirty << "\n";
}

bool RunIntermediate() {
  const int SIZE = 20;
  int numbers[SIZE];
  int negativeSum = 0;
  bool hasPositive = false;

  // The largest possible product is 100^20, which has 41 digits.
  const int PRODUCT_DIGITS = 2 * SIZE + 1;
  int product[PRODUCT_DIGITS] = {1};

  std::cout << "\nIntermediate level: positive product and negative sum\n";

  // Use two rows to keep all the values readable.
  for (int i = 0; i < SIZE; ++i) {
    numbers[i] = RandomNumber(-100, 100);
    std::cout << std::setw(5) << numbers[i];
    if ((i + 1) % 10 == 0) {
      std::cout << '\n';
    }
  }

  for (int i = 0; i < SIZE; ++i) {
    if (numbers[i] > 0) {
      hasPositive = true;
      int carry = 0;

      // Multiply one decimal digit at a time, from units to higher places.
      for (int digit = 0; digit < PRODUCT_DIGITS; ++digit) {
        const int value = product[digit] * numbers[i] + carry;
        product[digit] = value % 10;
        carry = value / 10;
      }

      // A remaining carry would fall outside the digit array.
      if (carry != 0) {
        std::cerr << "Error: positive product exceeds the digit capacity.\n";
        return false;
      }
    } else if (numbers[i] < 0) {
      negativeSum += numbers[i];
    }
  }

  // Skip leading zeroes, then print the digits from highest to lowest.
  int digit = PRODUCT_DIGITS - 1;
  while (digit > 0 && product[digit] == 0) {
    --digit;
  }

  std::cout << "Positive product: ";
  for (; digit >= 0; --digit) {
    std::cout << product[digit];
  }
  if (!hasPositive) {
    std::cout << " (no positive elements)";
  }

  std::cout << "\nNegative sum: " << negativeSum << '\n';
  return true;
}

void RunAdvanced() {
  const int SIZE = 15;
  const int MAX_VALUE = 20;
  int numbers[SIZE];
  int frequencies[MAX_VALUE + 1] = {};

  std::cout << "\nAdvanced level: histogram\n";
  std::cout << "Array: ";

  // Each value is the index of its own frequency counter.
  for (int i = 0; i < SIZE; ++i) {
    numbers[i] = RandomNumber(1, MAX_VALUE);
    ++frequencies[numbers[i]];
    std::cout << std::setw(3) << numbers[i];
  }

  std::cout << "\nValue | Count | Histogram\n"
            << "------+-------+----------------\n";

  for (int value = 1; value <= MAX_VALUE; ++value) {
    std::cout << std::setw(5) << value << " | "
              << std::setw(5) << frequencies[value] << " | ";
    // Draw one star for each occurrence of the current value.
    for (int star = 0; star < frequencies[value]; ++star) {
      std::cout << '*';
    }
    std::cout << '\n';
  }
}

int main() {
  InitializeRandomGenerator();
  RunBasic();
  if (!RunIntermediate()) {
    return EXIT_FAILURE;
  }
  RunAdvanced();

  // A buffered write error may only become visible when flushing stdout.
  if (!std::cout.flush()) {
    std::cerr << "Error: could not write program output.\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
