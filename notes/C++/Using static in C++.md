# Using `static` in C++

In C++, the **`static`** keyword controls either **storage duration** (lifetime in memory) or **linkage** (visibility across files), depending on where you place it.

Because it is overloaded across four distinct contexts, it helps to separate its behavior inside functions, at file/namespace scope, and inside classes.

---

## 1. Local `static` Variables (Inside Functions)
When applied to a local variable inside a function or block, `static` changes its **storage duration** from automatic (stack) to static (data/BSS segment).

* **Lifetime:** The variable is allocated once and persists for the entire lifetime of the program, retaining its value between function calls.
* **Initialization:** It is initialized lazily the *first* time execution reaches its declaration. Since C++11, this initialization is guaranteed to be thread-safe ("magic statics").
* **Scope:** It remains accessible only inside that specific function.

```cpp
void counter() {
    static int count = 0; // Initialized only once
    count++;
    std::cout << count << '\n'; // Prints 1, then 2, then 3...
}
```

> **Embedded & Threading Caveat:** In embedded environments (like FreeRTOS on ESP32/STM32), thread-safe initialization of local statics uses hidden guard variables and mutexes/locks under the hood. In resource-constrained or ISR contexts, you may need `-fno-threadsafe-statics` or should avoid non-trivial local statics.

---

## 2. File / Namespace Scope `static` (Internal Linkage)
When applied to free functions or global variables outside a class, `static` controls **linkage** rather than lifetime (globals already have static storage duration).

* **Internal Linkage:** The symbol is restricted to the current translation unit (the `.cpp` file being compiled).
* **Linker Isolation:** Other `.cpp` files cannot see it via `extern`, and defining a `static` function or variable with the same name in two different `.cpp` files will not cause duplicate symbol linker errors.

```cpp
// File: driver.cpp
static int buffer_index = 0; // Private to driver.cpp

static void reset_hardware() { // Private helper function
    buffer_index = 0;
}
```

> **Modern C++ Convention:** For hiding implementation details inside a `.cpp` file, modern C++ generally prefers **anonymous namespaces** (`namespace { ... }`) over `static` because anonymous namespaces also work for types, structs, and templates, whereas `static` only applies to variables and functions.

---

## 3. `static` Class Data Members
Inside a `class` or `struct`, `static` means the variable belongs to the **type itself** rather than any individual object instance.

* **Shared State:** Only one copy exists in memory, shared across all instances of the class (and accessible even if zero instances exist).
* **In-Class Initialization (C++17+):** Historically, non-const static members had to be declared in the header and defined separately in one `.cpp` file. Since C++17, you can use `static inline` to define and initialize them directly inside the class.

```cpp
class Sensor {
public:
    static inline int active_count = 0; // C++17: declared and defined in-place
    static constexpr double max_voltage = 3.3; // Implicitly inline

    Sensor() { active_count++; }
    ~Sensor() { active_count--; }
};

// Accessed via class scope:
int total = Sensor::active_count;
```

---

## 4. `static` Class Member Functions
A `static` member function belongs to the class scope and can be called without an object instance (`ClassName::func()`).

* **No `this` Pointer:** Because it is not tied to an instance, it does not receive an implicit `this` pointer.
* **Access Restrictions:** It cannot access non-static data members or call non-static member functions directly, and it cannot be marked `const` or `virtual`.
* **Common Uses:** Factory methods, utility helpers scoped to a class, and C-style callbacks (e.g., passing a static member function pointer to an OS task creator or hardware interrupt handler, often passing `this` via a `void*` context argument).

---

## Summary Table

| Context | Primary Effect | Lifetime | Visibility / Linkage |
| :--- | :--- | :--- | :--- |
| **Local variable** | Preserves state across calls | Entire program | Local block only |
| **Global variable / Free function** | Hides symbol from linker | Entire program | Current `.cpp` file (Internal) |
| **Class data member** | One shared copy per class | Entire program | Class access rules (`public`/`private`) |
| **Class member function** | Callable without an instance | N/A (code) | Class access rules (`public`/`private`) |
