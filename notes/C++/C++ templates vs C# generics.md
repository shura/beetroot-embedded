# C++ Templates vs. C# Generics & CRTP Summary

## 1. Core Architectural Differences

| Feature | C++ Templates | C# Generics |
| :--- | :--- | :--- |
| **Instantiation** | **Compile-time:** Generates distinct machine code for every unique type combination. | **Runtime (JIT):** Compiled once into IL; reuses native code for all reference types and creates separate code only for value types. |
| **Type Checking** | **Duck typing (Two-phase lookup):** Checked upon instantiation unless constrained by C++20 `concepts`. | **Strict upfront checking:** Requires explicit `where` constraints before the generic code compiles. |
| **Specialization** | **Supported:** Full and partial specialization allow custom implementations for specific types. | **Not supported:** All type arguments execute the exact same generic code path. |
| **Non-Type Parameters** | **Supported:** Accepts constant values (e.g., `std::array<int, 10>`). | **Not supported:** Accepts types only. |
| **Runtime Metadata** | **Erased:** Template types do not exist as distinct metadata entities at runtime. | **Preserved (Reified):** Full type metadata is retained at runtime (`typeof(T)`). |
| **Variance** | **Invariant.** | **Supports Co/Contravariance** via `in` and `out` on interfaces and delegates. |

### Key Behavioral Takeaways
* **Code Bloat vs. Code Sharing:** C++ duplicates machine code per type instantiation; C# shares machine code across all pointer-sized reference types.
* **Header Files vs. Assemblies:** C++ template definitions typically reside in header files (or C++20 modules) for compile-time expansion, whereas C# generics compile into `.dll` assemblies with full metadata.

---

## 2. Practical Code Comparisons

* **Constraints & Operators:** C++ allows operators like `+` implicitly or via C++20 `concepts` (`requires(T a, T b) { a + b; }`). C# requires explicit interfaces such as `where T : IAdditionOperators<T, T, T>`.
* **Fixed-Size Buffers:** C++ can bake capacities into the type on the stack (`RingBuffer<int, 64>`). C# must pass sizes at runtime via constructors (`new RingBuffer<int>(64)`), allocating on the managed heap.
* **Type Specialization:** C++ provides compile-time specialization (`template <> struct Serializer<bool>`). C# relies on runtime type checks (`if (val is bool b)`) or method overloads.
* **Variadic Arguments:** C++ unpacks arbitrary argument types at compile time with zero heap allocations using fold expressions (`((std::cout << args << ' '), ...)`). C# uses `params` arrays or `ReadOnlySpan<object>`, which boxes value types onto the heap.

---

## 3. Curiously Recurring Template Pattern (CRTP)

**Definition:** A C++ idiom where a derived class inherits from a base class template parameterized by the derived class itself:
```cpp
class Derived : public Base<Derived> { ... };
```

### Mechanics & Benefits
* **Static Polymorphism:** The base class casts `this` to `Derived*` via `static_cast` to invoke derived methods at compile time, allowing function inlining and eliminating `virtual` function / vtable (`vptr`) overhead.
* **Compile-Time Mixins:** Enables injecting reusable boilerplate functionality (such as comparison operators or `std::enable_shared_from_this`) into unrelated classes without runtime cost.

### Trade-offs & Modern Alternatives
* **No Heterogeneous Collections:** `Base<DerivedA>` and `Base<DerivedB>` are distinct, unrelated types and cannot be stored together in a single `std::vector<Base*>`. Mixed collections require `virtual` inheritance or `std::variant`.
* **C++23 Deducing `this`:** Explicit object parameters (`void read(this auto&& self)`) allow base classes to deduce the derived type directly, replacing traditional CRTP boilerplate.
