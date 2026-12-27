#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <new>
#include <sstream>
#include <stdexcept>
#include <string>

using std::size_t;

// Advanced level, variant 12. Only the first size_ elements are in use.
template <typename T>
class SimpleVector {
 public:
  SimpleVector() = default;

  // A shallow copy would make two vectors own the same array.
  SimpleVector(const SimpleVector&) = delete;
  SimpleVector& operator=(const SimpleVector&) = delete;

  ~SimpleVector() {
    // Release the last buffer allocated by reserve.
    delete[] data_;
    data_ = nullptr;
  }

  size_t size() const { return size_; }
  size_t capacity() const { return capacity_; }
  T* data() { return data_; }

  void resize(size_t newSize) {
    reserve(newSize);
    // New integers start at zero. Shrinking keeps the allocation.
    for (size_t i = size_; i < newSize; ++i) {
      data_[i] = T{};
    }
    size_ = newSize;
  }

  void pushBack(T value) {
    if (size_ == capacity_) {
      if (capacity_ > std::numeric_limits<size_t>::max() / 2) {
        throw std::length_error("Vector capacity overflow.");
      }
      // Allocate one slot initially, then double the capacity when full.
      reserve(capacity_ == 0 ? 1 : 2 * capacity_);
    }
    data_[size_] = value;
    ++size_;
  }

  void popBack() {
    if (size_ == 0) {
      throw std::out_of_range("Cannot remove from an empty vector.");
    }
    // Keep the last slot for the next insertion.
    --size_;
  }

 private:
  void reserve(size_t newCapacity) {
    if (newCapacity <= capacity_) {
      return;
    }

    // Allocate and copy before releasing the old array.
    T* buffer = new T[newCapacity];
    try {
      for (size_t i = 0; i < size_; ++i) {
        buffer[i] = data_[i];
      }
    } catch (...) {
      // If copying fails, discard the incomplete array.
      delete[] buffer;
      buffer = nullptr;
      throw;
    }

    // The copy is complete. Replace the old allocation.
    delete[] data_;
    data_ = buffer;
    capacity_ = newCapacity;
  }

  T* data_ = nullptr;
  size_t size_ = 0;
  size_t capacity_ = 0;
};

// Read one complete line so extra numbers cannot leak into the next prompt.
template <typename T>
void readValues(const char* prompt, T* values, size_t count) {
  while (true) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
      throw std::runtime_error("Input ended before all values were read.");
    }

    std::istringstream input(line);
    std::string token;
    size_t i = 0;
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
    std::cerr << "Enter exactly " << count << " integer(s) on one line.\n";
  }
}

void printArray(const int* values, size_t count) {
  for (size_t i = 0; i < count; ++i) {
    std::cout << (i == 0 ? "" : " ") << values[i];
  }
  std::cout << '\n';
}

// Basic level, variant 12. Indices start at zero.
long long sumOddIndices(const int* values, size_t count) {
  long long sum = 0;
  for (size_t i = 1; i < count; i += 2) {
    sum += values[i];
  }
  return sum;
}

// Intermediate level, variant 12. The two rows never overlap.
void rotateRight(const int* source, int* result, int count, long long k) {
  if (count <= 0) {
    throw std::invalid_argument("Rotation requires a non-empty array.");
  }
  // Reduce K first so even the smallest signed value is safe.
  long long shift = k % count;
  if (shift < 0) {
    shift += count;
  }
  for (int i = 0; i < count; ++i) {
    result[(i + shift) % count] = source[i];
  }
}

void runAdvanced(const int* values, size_t count) {
  std::cout << "\nAdvanced level: dynamic vector\n";
  SimpleVector<int> numbers;
  for (size_t i = 0; i < count; ++i) {
    numbers.pushBack(values[i]);
    std::cout << "pushBack(" << values[i] << "): size=" << numbers.size()
              << ", capacity=" << numbers.capacity() << '\n';
  }

  // Add a temporary zero, then remove it before sorting.
  numbers.resize(count + 1);
  std::cout << "After resize: size=" << numbers.size()
            << ", capacity=" << numbers.capacity() << '\n';
  printArray(numbers.data(), numbers.size());

  numbers.popBack();
  std::cout << "After popBack: size=" << numbers.size()
            << ", capacity=" << numbers.capacity() << '\n';
  std::sort(numbers.data(), numbers.data() + numbers.size());
  std::cout << "Sorted array: ";
  printArray(numbers.data(), numbers.size());
}

int main() {
  int* matrix = nullptr;
  int status = EXIT_SUCCESS;
  try {
    std::cout.exceptions(std::ios::badbit | std::ios::failbit);
    std::cout << "Basic level: sum at odd indices\n";
    int count;
    do {
      readValues("Enter a positive array size: ", &count, 1);
      if (count <= 0) {
        std::cerr << "The array size must be positive.\n";
      }
    } while (count <= 0);

    // One dynamic 2 x n matrix: row 0 is the input, row 1 is the rotation.
    const size_t n = count;
    matrix = new int[2 * n];
    int* original = matrix;
    int* shifted = original + n;
    readValues("Enter the array on one line: ", original, n);
    std::cout << "Original: ";
    printArray(original, n);
    std::cout << "Sum at odd indices: " << sumOddIndices(original, n) << '\n';

    std::cout << "\nIntermediate level: rotate right\n";
    long long k;
    readValues("Enter K: ", &k, 1);
    rotateRight(original, shifted, count, k);
    std::cout << "Rotated: ";
    printArray(shifted, n);

    runAdvanced(shifted, n);
    std::cout.flush();
  } catch (const std::bad_alloc&) {
    std::cerr << "Error: not enough memory.\n";
    status = EXIT_FAILURE;
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    status = EXIT_FAILURE;
  }
  // Both rows share one allocation. Free it once, also on input errors.
  delete[] matrix;
  matrix = nullptr;
  return status;
}
