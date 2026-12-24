To solve a system of linear equations Ax = b in GNU Octave, use the left division operator (`\`) as `x = A \ b`.

### Basic Example (`A \ b`)
Suppose you want to solve:
* 3x₁ + 4x₂ + 5x₃ = 4
* x₁ + 3x₂ + x₃ = 9
* 3x₁ + 5x₂ + 9x₃ = 2

In Octave, enter the coefficient matrix `A` and column vector `b`, then solve for `x`:

```octave
A = [3 4 5; 1 3 1; 3 5 9];
b = [4; 9; 2];
x = A \ b;
```

See the [GNU Octave Solving Systems of Linear Equations documentation](https://octave.org) for more details on how `\` handles different matrix shapes and singular cases.

### Why Use `\` Instead of `inv(A) * b`?
* **Better accuracy and speed:** `A \ b` uses factorizations (like LU or QR) rather than explicitly computing the matrix inverse.
* **Singular or rectangular matrices:** If `A` is singular (determinant is zero) or non-square, `A \ b` computes a minimum-norm or least-squares solution without blowing up with `Inf` or `NaN` like `inv(A)` can.

### Other Helpful Functions
* **`linsolve(A, b, opts)`:** Solves $Ax = b$ (or $A^Tx = b$ with `opts.TRANSA = true`) and lets you pass matrix structure hints like `UT` (upper triangular), `LT` (lower triangular), or `POSDEF` (positive definite).
* **`rref([A b])`:** Computes the reduced row echelon form of an augmented matrix. This is handy for inspecting rank, free variables, or dependent equations (wrap in `rats(rref([A b]))` to view fractions).
* **`cond(A)` and `det(A)`:** Check matrix conditioning and determinant before solving if you suspect near-singularity or numerical instability.
