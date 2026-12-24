# SRAM vs. PSRAM

## Overview

**SRAM (Static RAM)**  
Fast, low-latency memory built directly onto the MCU die (6-transistor flip-flop per bit; no refresh required).

**PSRAM (Pseudo-SRAM)**  
High-capacity, lower-cost memory using DRAM-style cells (1T1C) with built-in self-refresh logic behind an SRAM-like interface.

## Comparison Table

| Feature | SRAM | PSRAM |
|---------|------|-------|
| **Placement** | On-chip (internal to MCU) | External (Quad/Octo-SPI, HyperBus, FMC) or SiP |
| **Capacity** | Tens of KB to a few MB | ~4 MB to 64+ MB |
| **Speed / Latency** | Highest bandwidth, deterministic latency | Slower (bus limits, cache misses, refresh overhead) |
| **Volatility** | Volatile | Volatile |

## Memory Placement Rules

### Use SRAM for:
- RTOS task stacks
- ISRs and ISR buffers
- Tight DSP/control loops
- DMA targets (subject to chip bus rules)
- Frequently accessed ("hot") variables

### Use PSRAM for:
- Camera framebuffers
- UI/display buffers (e.g., LVGL)
- Audio ring buffers
- TLS/HTTP buffers
- Large ML weights/tensors

## ⚠️ Key Gotchas

- **Cache thrashing** from random access to large structs
- **Bus contention** if external flash and PSRAM share a SPI bus