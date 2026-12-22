# C++ Memory Management: Copy & Move Semantics (Rule of Five)

My personal notes on how C++ handles copying and moving objects in memory.

---

## 1. Shallow Copy vs. Deep Copy
* **Shallow Copy (Default):** Copies member-by-member. If a class has a raw pointer, it only copies the memory address—so both objects point to the exact same heap memory. Changing one affects the other, and when both go out of scope, they try to `delete` the same address (double-free crash).
* **Deep Copy (Custom):** Allocates brand-new heap memory and copies the actual values over. Both objects stay completely independent.

---

## 2. The Rule of Five
Whenever a class manually manages raw memory (`new` / `delete`), we need to define 5 special functions:

| Function | When it runs | What it does |
| :--- | :--- | :--- |
| **Destructor** | Object goes out of scope | Frees the heap memory (`delete[] data`) |
| **Copy Constructor** | Brand-new object from existing (`Array b = a;`) | Allocates fresh memory and deep-copies elements |
| **Copy Assignment** | Existing object overwritten (`b = a;`) | Frees old memory, allocates new, deep-copies elements |
| **Move Constructor** | Brand-new object from temporary/rvalue (`Array b = std::move(a);`) | Steals the pointer address and sets source to `nullptr` |
| **Move Assignment** | Existing object overwritten by temporary/rvalue (`b = std::move(a);`) | Frees own old memory, steals pointer, sets source to `nullptr` |

---

## 3. Key Takeaways & Gotchas
* **Copy Constructor vs. Copy Assignment:**
  * In a **Copy Constructor**, the object is brand new, so we **never** call `delete[] data` before allocating.
  * In **Copy Assignment**, the object already exists and owns memory, so we **must** check `if (this != &rhs)` and `delete[] data` first to prevent memory leaks.
* **Why Move is Fast:** Instead of allocating new heap memory and looping through elements, move operations just steal the pointer in $O(1)$ time.
* **Resetting Moved-From Objects:** Always set `rhs.data = nullptr` after stealing a pointer so the source object's destructor doesn't free the memory we just took.
* **`noexcept` on Move:** Marking move functions `noexcept` lets STL containers like `std::vector` safely use move instead of falling back to slow copies.
* **Law of the Big Two & Rule of Zero:** If we use smart pointers (`std::unique_ptr`), we don't need a custom destructor (**Big Two**). If we use `std::vector`, C++ handles everything automatically (**Rule of Zero**).

---

## 4. How to Compile & Test Locally
```bash
clang++ -std=c++17 -fsanitize=address rule_of_five.cpp -o prog
./prog

