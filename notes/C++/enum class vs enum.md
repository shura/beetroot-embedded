# C++ `enum class` vs. Traditional `enum`

**`enum class` (scoped enumeration) is a type-safe enumeration introduced in C++11 that scopes its enumerators inside the enum's name and prevents implicit conversion to integers.**

While a traditional `enum` (unscoped enumeration) acts mostly like a set of named integer constants, `enum class` behaves like strongly typed enums in modern languages.

---

## Key Differences

| Feature | Traditional `enum` (Unscoped) | `enum class` (Scoped) |
| :--- | :--- | :--- |
| **Scope** | Leaks enumerators into the surrounding scope. | Encloses enumerators inside the enum's scope (`EnumName::Value`). |
| **Implicit Conversion** | Implicitly converts to `int` (or other integral types). | **No implicit conversion**; requires an explicit `static_cast`. |
| **Type Safety** | Weak; allows comparing values from completely different enums. | Strong; comparing two different `enum class` types causes a compiler error. |
| **Underlying Type** | Compiler-dependent (usually `int`), though configurable since C++11. | Defaults to `int`, and can be explicitly specified (e.g., `: uint8_t`). |
| **Forward Declaration** | Only possible if the underlying type is explicitly specified. | Always possible (since the default underlying type is known to be `int`). |

---

## Practical Examples

### 1. Scoping and Name Collisions
With a standard `enum`, enumerator names live in the outer scope, easily causing name clashes.

```cpp
// Traditional enum: Name collision!
enum Color { Red, Green, Blue };
enum AlertLevel { Green, Yellow, Red }; // Compiler Error: 'Red' and 'Green' redefined

// enum class: Properly scoped
enum class Color { Red, Green, Blue };
enum class AlertLevel { Green, Yellow, Red }; // Valid

Color c = Color::Red;
AlertLevel a = AlertLevel::Red;
```

### 2. Implicit Conversions and Type Safety
Traditional enums silently decay into integers, which can hide bugs. `enum class` enforces strict type boundaries.

```cpp
enum OldStatus { Ok = 0, Error = 1 };
enum OldMode { Auto = 0, Manual = 1 };

OldStatus s = Ok;
int x = s;                 // Allowed: implicitly converts to int
if (s == Auto) { ... }     // Allowed: compares 0 == 0, even though types are unrelated!

enum class Status { Ok = 0, Error = 1 };
enum class Mode { Auto = 0, Manual = 1 };

Status s2 = Status::Ok;
// int y = s2;             // Compiler Error: no implicit conversion
// if (s2 == Mode::Auto)   // Compiler Error: cannot compare different types

int y = static_cast<int>(s2); // Valid: explicit cast required
```

### 3. Controlling Memory Size (Underlying Type)
In memory-constrained environments (such as microcontrollers), you can explicitly set the underlying storage size to save RAM.

```cpp
#include <cstdint>

// Uses only 1 byte instead of the default 4-byte int
enum class PinState : uint8_t {
    Low = 0,
    High = 1
};
```

### 4. Forward Declarations
Because the compiler always knows the default underlying type of an `enum class` (`int`), you can forward-declare it in header files without exposing its values, reducing compilation dependencies.

```cpp
// Header file (.h)
enum class ErrorCode; // Valid forward declaration
void handleError(ErrorCode code);
```

---

## When to Use Which?

* **Use `enum class` by default** in modern C++. It prevents namespace pollution and catches accidental type mismatches at compile time.
* **Use plain `enum`** only when interacting with legacy C APIs, or when you intentionally want bitmask flags that freely combine via bitwise operators (`|`, `&`) without writing operator overloads.
