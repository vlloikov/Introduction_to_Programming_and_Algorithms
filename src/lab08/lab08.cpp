#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>

const std::size_t MAX_SEARCH_LENGTH = 4096;

bool CheckOutput() {
  if (std::cout.flush()) {
    return true;
  }

  std::cerr << "Error: could not write program output.\n";
  return false;
}

bool ReadLine(const char* prompt, std::string& line) {
  std::cout << prompt;
  if (!CheckOutput()) {
    return false;
  }

  if (std::getline(std::cin, line)) {
    return true;
  }

  if (std::cin.eof() && !std::cin.bad()) {
    std::cerr << "Error: input ended before the next line was read.\n";
  } else {
    std::cerr << "Error: could not read the line.\n";
  }

  return false;
}

bool IsAscii(const std::string& line) {
  for (char character : line) {
    if (static_cast<unsigned char>(character) > 127) {
      return false;
    }
  }

  return true;
}

bool ReadAsciiLine(const char* prompt, std::string& line,
                   std::size_t minLength, std::size_t maxLength) {
  while (ReadLine(prompt, line)) {
    if (line.size() > maxLength) {
      std::cerr << "Error: enter at most " << maxLength << " characters.\n";
    } else if (!IsAscii(line)) {
      std::cerr << "Error: enter ASCII characters only.\n";
    } else if (line.size() < minLength) {
      std::cerr << "Error: enter at least " << minLength << " characters.\n";
    } else {
      return true;
    }
  }

  return false;
}

bool RunBasic() {
  std::cout << "Basic level: concatenate two strings\n";

  std::string first;
  std::string second;
  if (!ReadLine("Enter the first string: ", first) ||
      !ReadLine("Enter the second string: ", second)) {
    return false;
  }

  const std::string result = first + second;
  std::cout << "Result: \"" << result << "\"\n";
  return true;
}

bool RunIntermediate() {
  const std::size_t START_INDEX = 3;
  const std::size_t COUNT = 5;

  std::cout << "\nIntermediate level: extract a substring\n";

  std::string line;
  if (!ReadAsciiLine("Enter a string: ", line, START_INDEX + COUNT,
                     std::string::npos)) {
    return false;
  }

  std::cout << "Substring: \"" << line.substr(START_INDEX, COUNT) << "\"\n";
  return true;
}

std::string FindLongestCommonSubstring(const std::string& first,
                                       const std::string& second) {
  std::vector<std::size_t> previous(second.size() + 1, 0);
  std::vector<std::size_t> current(second.size() + 1, 0);

  std::size_t bestLength = 0;
  std::size_t bestEnd = 0;

  for (std::size_t i = 1; i <= first.size(); ++i) {
    for (std::size_t j = 1; j <= second.size(); ++j) {
      // A match extends the common suffix. A mismatch breaks it.
      if (first[i - 1] == second[j - 1]) {
        current[j] = previous[j - 1] + 1;
      } else {
        current[j] = 0;
      }

      if (current[j] > bestLength) {
        bestLength = current[j];
        bestEnd = i;
      }
    }

    previous.swap(current);
  }

  return first.substr(bestEnd - bestLength, bestLength);
}

bool RunAdvanced() {
  std::cout << "\nAdvanced level: longest common substring\n";

  std::string first;
  std::string second;
  if (!ReadAsciiLine("Enter the first string: ", first, 0, MAX_SEARCH_LENGTH) ||
      !ReadAsciiLine("Enter the second string: ", second, 0, MAX_SEARCH_LENGTH)) {
    return false;
  }

  const std::string result = FindLongestCommonSubstring(first, second);
  std::cout << "Longest common substring: \"" << result << "\"\n";
  std::cout << "Length: " << result.size() << '\n';
  return true;
}

int main() {
  try {
    if (!RunBasic() || !RunIntermediate() || !RunAdvanced() || !CheckOutput()) {
      return EXIT_FAILURE;
    }
  } catch (const std::bad_alloc&) {
    std::cerr << "Error: not enough memory to process the strings.\n";
    return EXIT_FAILURE;
  } catch (const std::length_error&) {
    std::cerr << "Error: the resulting string is too large.\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}