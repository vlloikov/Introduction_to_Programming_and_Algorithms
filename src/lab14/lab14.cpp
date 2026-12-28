#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

// Basic level, variant 12: a 24-hour clock from Lab 13.
class Clock {
 private:
  int hours;
  int minutes;
  int seconds;

 public:
  // A clock without arguments starts at midnight.
  Clock() : hours(0), minutes(0), seconds(0) {
    std::cout << "Clock: default constructor\n";
  }

  // Reject invalid time before the object can be used.
  Clock(int hours, int minutes, int seconds) {
    if (!set(hours, minutes, seconds)) {
      throw std::invalid_argument("Invalid time. Use 0-23, 0-59, 0-59.");
    }
    std::cout << "Clock: parameterized constructor\n";
  }

  // Show the final time when the clock leaves its scope.
  ~Clock() {
    std::cout << "Clock: destructor, time = ";
    print();
  }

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
    std::printf("%02d:%02d:%02d\n", hours, minutes, seconds);
  }
};

// Intermediate level: copy both parts of a complex number.
class Complex {
 private:
  double real;
  double imaginary;

 public:
  // The default complex number is zero.
  Complex() : real(0), imaginary(0) {
    std::cout << "Complex: default constructor\n";
  }

  // Initialize the real and imaginary parts from the input.
  Complex(double real, double imaginary) : real(real), imaginary(imaginary) {
    if (!std::isfinite(real) || !std::isfinite(imaginary)) {
      throw std::invalid_argument("Both parts must be finite.");
    }
    std::cout << "Complex: parameterized constructor\n";
  }

  // Each object gets its own pair of numbers.
  Complex(const Complex& other) : real(other.real), imaginary(other.imaginary) {
    std::cout << "Complex: copy constructor\n";
  }

  // The number has no dynamic storage to release.
  ~Complex() {
    std::cout << "Complex: destructor, value = ";
    print();
  }

  void conjugate() { imaginary = -imaginary; }

  void print() const {
    std::cout << real << (imaginary < 0 ? " - " : " + ")
              << std::abs(imaginary) << "i\n";
  }
};

// Passing an existing object by value calls the copy constructor.
Complex conjugateCopy(Complex number) {
  number.conjugate();
  return number;
}

// Advanced level: store CHAR_BIT bits in each dynamically allocated byte.
class Bitset {
 private:
  int bitCount = 0;
  unsigned char* bytes = nullptr;

  int byteCount() const {
    return bitCount / CHAR_BIT + (bitCount % CHAR_BIT != 0);
  }

  void checkIndex(int index) const {
    if (index < 0 || index >= bitCount) {
      throw std::out_of_range("Bit index out of range.");
    }
  }

 public:
  // The empty bitset owns no buffer.
  Bitset() { std::cout << "Bitset: default constructor\n"; }

  // Allocate just enough bytes and initialize every bit to zero.
  explicit Bitset(int size) : bitCount(size) {
    if (size < 0) {
      throw std::invalid_argument("Bitset size cannot be negative.");
    }
    bytes = new unsigned char[byteCount()]{};
    std::printf("Bitset: size constructor (%d bits)\n", bitCount);
  }

  // Allocate a separate buffer so mutations never affect the original.
  Bitset(const Bitset& other) : bitCount(other.bitCount) {
    if (bitCount > 0) {
      bytes = new unsigned char[byteCount()];
      std::copy_n(other.bytes, byteCount(), bytes);
    }
    std::printf("Bitset: copy constructor (%d bits)\n", bitCount);
  }

  // Copy first. If allocation fails, the destination keeps its old data.
  Bitset& operator=(const Bitset& other) {
    if (this != &other) {
      Bitset copy(other);
      std::swap(bitCount, copy.bitCount);
      std::swap(bytes, copy.bytes);
      // The temporary now owns the old buffer and releases it on return.
    }
    return *this;
  }

  // Each buffer has exactly one owner.
  ~Bitset() {
    delete[] bytes;
    std::printf("Bitset: destructor (%d bits)\n", bitCount);
  }

  void set(int index) {
    checkIndex(index);
    bytes[index / CHAR_BIT] |= 1u << (index % CHAR_BIT);
  }

  void reset(int index) {
    checkIndex(index);
    bytes[index / CHAR_BIT] &= ~(1u << (index % CHAR_BIT));
  }

  bool test(int index) const {
    checkIndex(index);
    return (bytes[index / CHAR_BIT] & (1u << (index % CHAR_BIT))) != 0;
  }

  int count() const {
    int total = 0;
    for (int i = 0; i < bitCount; ++i) {
      if (test(i)) {
        ++total;
      }
    }
    return total;
  }

  // As in std::bitset, bit zero is the rightmost character.
  std::string to_string() const {
    std::string result(bitCount, '0');
    for (int i = 0; i < bitCount; ++i) {
      if (test(i)) {
        result[bitCount - 1 - i] = '1';
      }
    }
    return result;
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
  std::cout << "\nBasic level: Clock\n";
  int time[3];
  readValues("Enter hours, minutes and seconds: ", time, 3);

  Clock midnight;
  std::cout << "Default: ";
  midnight.print();

  Clock clock(time[0], time[1], time[2]);
  std::cout << "Before: ";
  clock.print();
  clock.tick();
  std::cout << "After: ";
  clock.print();
}

void runIntermediate() {
  std::cout << "\nIntermediate level: Complex\n";
  double parts[2];
  readValues("Enter real and imaginary parts: ", parts, 2);

  Complex original(parts[0], parts[1]);
  Complex result = conjugateCopy(original);
  std::cout << "Original: ";
  original.print();
  std::cout << "Conjugate: ";
  result.print();
}

void printBits(const char* label, const Bitset& bits) {
  std::cout << label << bits.to_string() << ", count = " << bits.count() << '\n';
}

void runAdvanced() {
  std::cout << "\nAdvanced level: Bitset\n";
  int input[2];
  readValues("Enter size (1-1024) and index (from 0): ", input, 2);
  const int size = input[0];
  const int index = input[1];
  if (size < 1 || size > 1024) {
    throw std::invalid_argument("Size must be from 1 to 1024.");
  }

  Bitset original(size);
  original.set(0);
  original.set(index);
  Bitset copy(original);
  Bitset assigned;
  std::cout << "Assigning to an existing bitset\n";
  assigned = original;

  copy.reset(index);
  assigned.reset(0);
  printBits("Original: ", original);
  printBits("Copy:     ", copy);
  printBits("Assigned: ", assigned);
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
