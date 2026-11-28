#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <new>
#include <random>
#include <sstream>
#include <string>

const int MAX_FACTORIAL = 10;
const int MIN_GUESS = 1;
const int MAX_GUESS = 100;

static_assert(std::numeric_limits<int>::max() >= 3628800,
              "The int type must be able to hold 10!.");

bool CheckOutput() {
  if (std::cout.flush()) {
    return true;
  }

  std::cerr << "Error: could not write program output.\n";
  return false;
}

bool ReadInteger(const char* prompt, int minValue, int maxValue, int& value) {
  while (true) {
    std::cout << prompt;
    if (!CheckOutput()) {
      return false;
    }

    std::string line;
    if (!std::getline(std::cin, line)) {
      if (std::cin.eof() && !std::cin.bad()) {
        std::cerr << "Error: input ended before a number was entered.\n";
      } else {
        std::cerr << "Error: could not read the number.\n";
      }
      return false;
    }

    std::istringstream input(line);
    int number;
    std::string extra;
    if (!(input >> number) || (input >> extra)) {
      std::cerr << "Error: enter exactly one integer.\n";
      continue;
    }

    if (number < minValue || number > maxValue) {
      std::cerr << "Error: enter a number from " << minValue
                << " to " << maxValue << ".\n";
      continue;
    }

    value = number;
    return true;
  }
}

int factorial(int n) {
  if (n < 0 || n > MAX_FACTORIAL) {
    return -1;
  }

  if (n <= 1) {
    return 1;
  }

  return n * factorial(n - 1);
}

bool isPowerOfTwo(int n) {
  return n > 0 && (n & (n - 1)) == 0;
}

bool RunBasic() {
  std::cout << "Basic level: factorial\n";

  int n;
  if (!ReadInteger("Enter an integer from 0 to 10: ", 0, MAX_FACTORIAL, n)) {
    return false;
  }

  std::cout << n << "! = " << factorial(n) << '\n';
  return true;
}

bool RunIntermediate() {
  std::cout << "\nIntermediate level: check for a power of two\n";

  int n;
  if (!ReadInteger("Enter an integer: ", std::numeric_limits<int>::min(),
                   std::numeric_limits<int>::max(), n)) {
    return false;
  }

  std::cout << n << (isPowerOfTwo(n) ? " is" : " is not")
            << " a power of two.\n";
  return true;
}

int GenerateSecret() {
  const std::time_t now = std::time(nullptr);
  unsigned seed = 0;

  if (now == static_cast<std::time_t>(-1)) {
    std::cerr << "Warning: system time is unavailable; using a fixed seed.\n";
  } else {
    seed = static_cast<unsigned>(now);
  }

  std::mt19937 generator(seed);
  std::uniform_int_distribution<int> distribution(MIN_GUESS, MAX_GUESS);
  return distribution(generator);
}

bool CheckGuess(int guess, int secret) {
  if (guess == secret) {
    return true;
  }

  std::cout << (guess < secret ? "The secret number is higher.\n"
                              : "The secret number is lower.\n");
  return false;
}

void PrintGameResult(int secret, unsigned long long attempts) {
  std::cout << "Correct! The secret number was " << secret << ".\n"
            << "Attempts: " << attempts << '\n';
}

bool RunAdvanced(int secret) {
  std::cout << "\nAdvanced level: guess the number\n"
            << "The secret number is between " << MIN_GUESS
            << " and " << MAX_GUESS << ".\n";

  int guess;
  unsigned long long attempts = 0;

  while (ReadInteger("Your guess: ", MIN_GUESS, MAX_GUESS, guess)) {
    ++attempts;

    if (CheckGuess(guess, secret)) {
      PrintGameResult(secret, attempts);
      return true;
    }
  }

  return false;
}

int main() {
  try {
    if (!RunBasic() || !RunIntermediate() ||
        !RunAdvanced(GenerateSecret()) || !CheckOutput()) {
      return EXIT_FAILURE;
    }
  } catch (const std::bad_alloc&) {
    std::cerr << "Error: not enough memory to process the input.\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}