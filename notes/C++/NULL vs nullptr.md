# `NULL` vs. `nullptr` in Modern C++

`NULL` is a legacy preprocessor macro typically defined as the integer `0`, whereas `nullptr` is a type-safe keyword introduced in C++11 (and adopted in C23) representing a true null pointer.

## Key Differences

| Feature | `NULL` | `nullptr` |
| :--- | :--- | :--- |
| **Definition** | Preprocessor macro (`#define NULL 0` or `((void*)0)` in C) | Built-in language keyword |
| **Data Type** | Integer type (`int`, `long`) or `void*` (in C) | `std::nullptr_t` (in C++) / `nullptr_t` (in C23) |
| **Implicit Conversion** | Converts to both integer and pointer types | Converts **only** to pointer types and `bool` (`false`) |
| **Function Overloading** | Causes compiler ambiguity or calls the `int` overload | Unambiguously resolves to the pointer overload |
| **Template Deduction** | Deduces as an integer (`int`), breaking pointer logic | Deduces as `std::nullptr_t`, preserving pointer semantics |
| **Macro Safety** | Can be accidentally `#undef`ined or redefined | Cannot be redefined (core keyword) |

## 1. Function Overloading

Because `NULL` is an integer constant in C++, the compiler struggles when a function is overloaded for both integers and pointers:

```cpp
void process(int value);
void process(char* ptr);

process(NULL);    // Error: ambiguous call (or silently calls process(int))
process(nullptr); // Unambiguously calls process(char*)
```

## 2. Template Type Deduction

Templates deduce types strictly from the arguments passed to them. If you pass `NULL` to a template function that forwards it to a pointer parameter, type deduction deduces `int`, resulting in a compilation error.

```cpp
void execute(int* ptr) {
    // ...
}

template <typename Func, typename Arg>
void forwardCall(Func f, Arg a) {
    f(a);
}

// forwardCall(execute, NULL);    // Error: Arg is deduced as `int`, cannot convert `int` to `int*`
forwardCall(execute, nullptr);    // OK: Arg is deduced as `std::nullptr_t`, which converts to `int*`
```

### Overloading on `std::nullptr_t`
Because `nullptr` has its own distinct type (`std::nullptr_t` in `<cstddef>`), you can write template specializations or function overloads specifically designed to handle null pointers at compile time:

```cpp
#include <cstddef>

void handle(int* ptr) { /* handle valid or null int* */ }
void handle(std::nullptr_t) { /* fast-path: guaranteed null at compile time */ }
```

## 3. Smart Pointers (`std::unique_ptr` & `std::shared_ptr`)

Smart pointers integrate directly with `std::nullptr_t` via dedicated constructors, assignment operators, and comparison operators, avoiding unnecessary temporary object creation.

### Initialization & Resetting
```cpp
#include <memory>

std::unique_ptr<int> ptr = nullptr; // Explicitly empty (same as default constructor)
ptr = std::make_unique<int>(42);

ptr = nullptr; // Deletes the managed int (42) and sets internal pointer to null
// Equivalent to: ptr.reset();
```

### Comparisons
Smart pointers overload `operator==` and `operator!=` specifically for `std::nullptr_t`:

```cpp
if (ptr == nullptr) {
    // True if ptr owns nothing
}

if (ptr != nullptr) {
    // True if ptr owns an object
}
```
*Note: Passing `NULL` here historically caused ambiguity in older C++ versions because `0` could sometimes conflict with implicit conversions, whereas `nullptr` matches the exact `std::nullptr_t` overload.*

### Custom Deleters and `std::nullptr_t`
When creating an empty `std::unique_ptr` with a custom deleter, `nullptr` acts as the first constructor argument so you can supply the deleter as the second:

```cpp
auto customDeleter = [](int* p) { delete p; };
std::unique_ptr<int, decltype(customDeleter)> customPtr(nullptr, customDeleter);
```

## Summary Rule
* **C++11 and newer:** Always use `nullptr`.
* **C23 and newer:** Prefer `nullptr`.
* **Legacy C (C17 and older):** Use `NULL`.
