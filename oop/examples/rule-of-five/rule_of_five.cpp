#include <iostream>
#include <utility> // For std::move

class Array {
private:
    int* data;
    size_t size;

public:
    // Regular Constructor
    Array(size_t s) : size(s), data(new int[s]) {
        for (size_t i = 0; i < size; i++) data[i] = i * 10;
    }

    // Destructor
    ~Array() {
        delete[] data; // Deleting nullptr is completely safe
    }

    // COPY CONSTRUCTOR
    Array(const Array& rhs) : size(rhs.size), data(new int[rhs.size]) {
        for (size_t i = 0; i < size; i++) {
            data[i] = rhs.data[i]; // Deep copy elements
        }
        std::cout << "Copy Constructor\n";
    }

    // COPY ASSIGNMENT OPERATOR (Existing object overwritten by lvalue)
    Array& operator=(const Array& rhs) {
        if (this != &rhs) {              // Guard against self-assignment (a = a)
            delete[] data;               // Free existing memory first!
            size = rhs.size;
            data = new int[size];        // Allocate fresh memory
            for (size_t i = 0; i < size; i++) {
                data[i] = rhs.data[i];   // Deep copy elements
            }
        }
        std::cout << "Copy Assignment\n";
        return *this;                    // Allows chaining (a = b = c)
    }

    // 3. MOVE CONSTRUCTOR (Brand-new object stealing from temporary/rvalue)
    Array(Array&& rhs) noexcept : size(rhs.size), data(rhs.data) {
        rhs.data = nullptr;              // Leave source in a safe, empty state
        rhs.size = 0;
        std::cout << "Move Constructor\n";
    }

    // 4. MOVE ASSIGNMENT OPERATOR (Existing object stealing from temporary/rvalue)
    Array& operator=(Array&& rhs) noexcept {
        if (this != &rhs) {              // Guard against self-move (a = std::move(a))
            delete[] data;               // Free our own old memory first!
            data = rhs.data;             // Steal the pointer
            size = rhs.size;
            rhs.data = nullptr;          // Leave source in a safe, empty state
            rhs.size = 0;
        }
        std::cout << "Move Assignment\n";
        return *this;
    }
};

int main() {
    Array a(5);                  // Regular Constructor

    Array b = a;                 // 1. Copy Constructor ('b' is new)
    Array c(5);                  // Regular Constructor
    c = a;                       // 2. Copy Assignment ('c' already exists)

    Array d = std::move(a);      // 3. Move Constructor ('d' is new, 'a' is now empty)
    Array e(5);                  // Regular Constructor
    e = std::move(b);            // 4. Move Assignment ('e' already exists, 'b' is now empty)
}

