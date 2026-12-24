# CISC vs. RISC

**RISC (Reduced Instruction Set Computer)** prioritizes fast, simple, fixed-length instructions that usually finish in one clock cycle, while **CISC (Complex Instruction Set Computer)** packs multi-step operations into variable-length instructions that can take multiple clock cycles.

## Side-by-Side Comparison

| Feature | RISC | CISC |
| :--- | :--- | :--- |
| **Instruction set** | Small, simple, uniform | Large, complex, multi-step |
| **Instruction length** | Fixed-length | Variable-length |
| **Memory access** | Load/store (registers first) | Direct memory operations allowed |
| **Clock cycles** | Typically 1 cycle per instruction | Often multiple cycles per instruction |
| **Code density** | More instructions (larger code size) | Fewer instructions (smaller code size) |
| **Pipelining & decoding** | Easier decoding, cleaner pipelining | Harder decoding, more complex control logic |
| **Typical examples** | ARM, RISC-V, MIPS | x86 (Intel, AMD) |

## How They Trade Off Performance

CPU execution time comes down to a balance of instruction count, cycles per instruction, and clock speed:

* **RISC** pushes more work onto compilers and uses more instructions per task, aiming for low cycles per instruction, strong pipelining, and lower power draw. That makes it the go-to for phones, tablets, embedded gear, and increasingly laptops and servers.
* **CISC** tries to shrink program length and preserve deep backward compatibility, which can complicate decoding and raise power/heat budgets.

## Where the Line Blurs Today

Modern chips borrow from both sides. High-end x86 processors break complex CISC instructions into RISC-like internal micro-operations to keep pipelines moving, while RISC architectures have grown wider instruction sets and extensions for heavy workloads.
