#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

void InitializeRandomGenerator() {
  const std::time_t now = std::time(nullptr);
  if (now == static_cast<std::time_t>(-1)) {
    std::cerr << "Warning: system time is unavailable; using a fixed seed.\n";
    std::srand(0);
    return;
  }

  std::srand(static_cast<unsigned>(now));
}

int RandomNumber(int minValue, int maxValue) {
  return minValue + std::rand() % (maxValue - minValue + 1);
}

bool CheckOutput() {
  if (std::cout.flush()) {
    return true;
  }

  std::cerr << "Error: could not write program output.\n";
  return false;
}

void RunBasic() {
  const int SIZE = 4;
  int matrix[SIZE][SIZE];

  std::cout << "Basic level: elements below the main diagonal\n";
  std::cout << "Matrix:\n";

  for (int row = 0; row < SIZE; ++row) {
    for (int column = 0; column < SIZE; ++column) {
      matrix[row][column] = RandomNumber(0, 100);
      std::cout << std::setw(5) << matrix[row][column];
    }
    std::cout << '\n';
  }

  std::cout << "Elements below the main diagonal:\n";
  for (int row = 1; row < SIZE; ++row) {
    for (int column = 0; column < row; ++column) {
      std::cout << std::setw(5) << matrix[row][column];
    }
    std::cout << '\n';
  }
}

void RunIntermediate() {
  const int SIZE = 5;
  int matrix[SIZE][SIZE];

  std::cout << "\nIntermediate level: diagonal averages\n";
  std::cout << "Matrix:\n";

  for (int row = 0; row < SIZE; ++row) {
    for (int column = 0; column < SIZE; ++column) {
      matrix[row][column] = RandomNumber(0, 100);
      std::cout << std::setw(5) << matrix[row][column];
    }
    std::cout << '\n';
  }

  int mainSum = 0;
  int secondarySum = 0;

  for (int i = 0; i < SIZE; ++i) {
    mainSum += matrix[i][i];
    secondarySum += matrix[i][SIZE - 1 - i];
  }

  // The center appears in both sums, so subtract it once.
  const int center = matrix[SIZE / 2][SIZE / 2];
  const int diagonalElements = 2 * SIZE - 1;
  const double combinedAverage =
      static_cast<double>(mainSum + secondarySum - center) / diagonalElements;

  std::cout << std::fixed << std::setprecision(2);
  std::cout << "Main diagonal average: "
            << static_cast<double>(mainSum) / SIZE << '\n';
  std::cout << "Secondary diagonal average: "
            << static_cast<double>(secondarySum) / SIZE << '\n';
  std::cout << "Combined diagonal average: " << combinedAverage << '\n';
}

bool ReadColumn(int values[], int size) {
  while (true) {
    std::cout << "Enter " << size << " integers from 1 to 100 on one line: ";
    if (!CheckOutput()) {
      return false;
    }

    std::string line;
    if (!std::getline(std::cin, line)) {
      if (std::cin.eof() && !std::cin.bad()) {
        std::cerr << "Error: input ended before the column was entered.\n";
      } else {
        std::cerr << "Error: could not read the column.\n";
      }
      return false;
    }

    std::istringstream input(line);
    int count = 0;
    for (; count < size; ++count) {
      if (!(input >> values[count]) ||
          values[count] < 1 || values[count] > 100) {
        break;
      }
    }

    std::string extra;
    if (count == size && !(input >> extra)) {
      return true;
    }

    std::cerr << "Error: enter exactly " << size
              << " integers from 1 to 100.\n";
  }
}

bool RunAdvanced() {
  const int ROWS = 5;
  const int CAPACITY = 6;
  int columns = 5;
  int matrix[ROWS][CAPACITY];

  std::cout << "\nAdvanced level: append a column\n";
  std::cout << "Original matrix:\n";

  for (int row = 0; row < ROWS; ++row) {
    for (int column = 0; column < columns; ++column) {
      matrix[row][column] = RandomNumber(1, 100);
      std::cout << std::setw(5) << matrix[row][column];
    }
    std::cout << '\n';
  }

  int newColumn[ROWS];
  if (!ReadColumn(newColumn, ROWS)) {
    return false;
  }

  for (int row = 0; row < ROWS; ++row) {
    matrix[row][columns] = newColumn[row];
  }
  ++columns;

  std::cout << "Matrix after appending the column:\n";
  for (int row = 0; row < ROWS; ++row) {
    for (int column = 0; column < columns; ++column) {
      std::cout << std::setw(5) << matrix[row][column];
    }
    std::cout << '\n';
  }

  return true;
}

int main() {
  InitializeRandomGenerator();
  RunBasic();
  RunIntermediate();

  if (!RunAdvanced() || !CheckOutput()) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}