#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using std::size_t;

// Basic level: a 24-hour clock with public fields.
class Clock {
 public:
  int hours = 0;
  int minutes = 0;
  int seconds = 0;

  bool set(int hours, int minutes, int seconds) {
    if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59 ||
        seconds < 0 || seconds > 59) {
      return false;
    }
    this->hours = hours;
    this->minutes = minutes;
    this->seconds = seconds;
    return true;
  }

  void tick() {
    if (++seconds == 60) {
      seconds = 0;
      if (++minutes == 60) {
        minutes = 0;
        hours = (hours + 1) % 24;
      }
    }
  }

  void print() const {
    std::cout << std::setfill('0') << std::setw(2) << hours << ':'
              << std::setw(2) << minutes << ':' << std::setw(2) << seconds
              << std::setfill(' ') << '\n';
  }
};

// Intermediate level: the caller owns the array for the entire queue lifetime.
class Queue {
 private:
  int* arr = nullptr;
  int front = 0;  // Next element to remove.
  int rear = 0;   // Next slot to fill.
  int capacity = 0;
  int count = 0;  // Distinguishes empty from full when front == rear.

 public:
  // The array reference lets the compiler determine its actual capacity.
  template <int n>
  void set(int (&arr)[n]) {
    this->arr = arr;
    capacity = n;
    front = rear = count = 0;
  }

  int getSize() const { return count; }
  int getCapacity() const { return capacity; }
  bool isEmpty() const { return count == 0; }
  bool isFull() const { return count == capacity; }

  bool push(int value) {
    if (isFull()) {
      return false;
    }
    arr[rear] = value;
    rear = (rear + 1) % capacity;
    ++count;
    return true;
  }

  bool pop(int& value) {
    if (isEmpty()) {
      return false;
    }
    value = arr[front];
    front = (front + 1) % capacity;
    --count;
    return true;
  }

  void print() const {
    for (int i = 0; i < count; ++i) {
      std::cout << (i ? " " : "") << arr[(front + i) % capacity];
    }
    std::cout << '\n';
  }
};

using Row = std::vector<double>;
using Matrix = std::vector<Row>;

// Advanced level: solve Ax = b and find the inverse in one elimination.
class MatrixSolver {
 private:
  Matrix system;

  void divideRow(Row& row, double divisor) const {
    for (double& value : row) {
      value /= divisor;
      if (!std::isfinite(value)) {
        throw std::overflow_error("Matrix value out of range.");
      }
    }
  }

 public:
  // Each input row contains n coefficients followed by the right-hand side.
  void set(const Matrix& rows) {
    if (rows.empty()) {
      throw std::invalid_argument("The system is empty.");
    }
    for (const Row& row : rows) {
      if (row.size() != rows.size() + 1) {
        throw std::invalid_argument("Expected n + 1 numbers per row.");
      }
      for (double value : row) {
        if (!std::isfinite(value)) {
          throw std::invalid_argument("All numbers must be finite.");
        }
      }
    }
    system = rows;
  }

  void solve(Row& solution, Matrix& inverse) const {
    const size_t n = system.size();
    if (n == 0) {
      throw std::logic_error("Set the system first.");
    }

    // Build [A | b | I]. Scale each row by its largest coefficient.
    Matrix work = system;
    for (size_t i = 0; i < n; ++i) {
      work[i].resize(2 * n + 1);
      work[i][n + 1 + i] = 1;
      double scale = 0;
      for (size_t j = 0; j < n; ++j) {
        scale = std::max(scale, std::abs(work[i][j]));
      }
      if (scale > 0) {
        divideRow(work[i], scale);
      } else if (work[i][n] != 0) {
        throw std::domain_error("No solution. The matrix has no inverse.");
      }
    }

    // Gauss-Jordan elimination with partial pivoting.
    const double epsilon = 1e-12;
    size_t rank = 0;
    for (size_t col = 0; col < n; ++col) {
      size_t pivot = rank;
      for (size_t i = rank + 1; i < n; ++i) {
        if (std::abs(work[i][col]) > std::abs(work[pivot][col])) {
          pivot = i;
        }
      }
      if (std::abs(work[pivot][col]) <= epsilon) {
        continue;
      }

      std::swap(work[rank], work[pivot]);
      divideRow(work[rank], work[rank][col]);
      for (size_t i = 0; i < n; ++i) {
        if (i == rank) {
          continue;
        }
        const double factor = work[i][col];
        for (size_t j = 0; j < work[i].size(); ++j) {
          work[i][j] -= factor * work[rank][j];
          if (!std::isfinite(work[i][j])) {
            throw std::overflow_error("Matrix value out of range.");
          }
        }
      }
      ++rank;
    }

    // A row of the form 0 = c, c != 0, makes the system inconsistent.
    for (size_t i = rank; i < n; ++i) {
      if (std::abs(work[i][n]) > epsilon) {
        throw std::domain_error("No solution. The matrix has no inverse.");
      }
    }
    if (rank < n) {
      throw std::domain_error("Infinitely many solutions. No inverse.");
    }

    // The reduced matrix is [I | x | A^-1].
    solution.resize(n);
    inverse.resize(n);
    for (size_t i = 0; i < n; ++i) {
      solution[i] = work[i][n];
      inverse[i].assign(work[i].begin() + n + 1, work[i].end());
    }
  }
};

template <typename T>
void readValues(const char* prompt, T* values, int count) {
  while (true) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
      throw std::runtime_error("Input ended before all values were read.");
    }
    std::istringstream input(line);
    std::string token;
    int i = 0;
    while (i < count && input >> token) {
      std::istringstream number(token);
      if (!(number >> values[i]) || !number.eof()) {
        break;
      }
      ++i;
    }
    if (i == count && !(input >> token)) {
      return;
    }
    std::cerr << "Enter exactly " << count << " numbers on one line.\n";
  }
}

void runBasic() {
  Clock clock;
  int time[3];
  while (true) {
    readValues("Enter hours, minutes and seconds: ", time, 3);
    if (clock.set(time[0], time[1], time[2])) {
      break;
    }
    std::cerr << "Use hours 0-23, minutes and seconds 0-59.\n";
  }
  std::cout << "Before: ";
  clock.print();
  clock.tick();
  std::cout << "After: ";
  clock.print();
}

void runIntermediate() {
  int storage[3];
  Queue queue;
  queue.set(storage);
  int values[4];
  readValues("Enter four integers for a queue of capacity 3: ", values, 4);
  for (int value : values) {
    if (!queue.push(value)) {
      int first;
      queue.pop(first);
      std::cout << "Queue full. Removed: " << first << '\n';
      queue.push(value);
    }
    std::cout << "Queue (" << queue.getSize() << "/" << queue.getCapacity()
              << "): ";
    queue.print();
  }
}

void runAdvanced() {
  int n;
  do {
    readValues("Enter the system size (1-100): ", &n, 1);
  } while (n < 1 || n > 100);

  Matrix rows(n, Row(n + 1));
  for (Row& row : rows) {
    readValues("Enter coefficients and right-hand side: ", row.data(), n + 1);
  }

  MatrixSolver solver;
  solver.set(rows);
  Row solution;
  Matrix inverse;
  solver.solve(solution, inverse);

  std::cout << std::setprecision(10) << "Solution:\n";
  for (int i = 0; i < n; ++i) {
    std::cout << "x" << i + 1 << " = " << solution[i] << '\n';
  }
  std::cout << "Inverse matrix:\n";
  for (const Row& row : inverse) {
    for (double value : row) {
      std::cout << value << ' ';
    }
    std::cout << '\n';
  }
}

int main() {
  try {
    runBasic();
    runIntermediate();
    runAdvanced();
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
