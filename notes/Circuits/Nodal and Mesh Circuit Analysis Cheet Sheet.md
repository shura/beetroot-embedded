# Nodal & Mesh Circuit Analysis: Sign Conventions & Edge Cases

The most common errors in nodal and mesh analysis are sign errors caused by trying to guess the "real" direction of current halfway through an equation. Treat the setup as a **strict mechanical rule**: apply one convention to every term, solve the algebra, and let the final signs tell you the actual directions.

---

## 1. The Main Rules

### Nodal Analysis (KCL): The "Everything Leaves" Rule

Your single invariant at every node is:
$$\sum I_{\text{leaving}} = 0$$

Stand at the node you are currently solving for ($V_{\text{here}}$) and write one term for every branch connected to it:

* **Any resistor:** Always write $+\dfrac{V_{\text{here}} - V_{\text{other}}}{R}$.
  * Never flip the numerator, even if $V_{\text{other}}$ is a higher voltage source.
  * If the other side is ground ($0\text{ V}$), this simplifies to $+\dfrac{V_{\text{here}}}{R}$.
* **Any current source:** Look at the arrow direction relative to $V_{\text{here}}$.
  * Arrow pointing **away** (leaving) $\rightarrow +I_s$
  * Arrow pointing **into** (entering) $\rightarrow -I_s$

> **Common pitfall:** When you move to a neighboring node ($V_2$), $V_2$ becomes $V_{\text{here}}$. The shared resistor term naturally flips from $\frac{V_1 - V_2}{R}$ to $\frac{V_2 - V_1}{R}$. You are not switching conventions; you are applying the same "$V_{\text{here}} - V_{\text{other}}$" rule from the new node's perspective.

**Example:** Node $V_1$ has a $2\text{ A}$ current source entering it, a $4\ \Omega$ resistor to ground, and a $6\ \Omega$ resistor to node $V_2$:
$$-2 + \frac{V_1 - 0}{4} + \frac{V_1 - V_2}{6} = 0$$

---

### Mesh Analysis (KVL): The "Everything Drops" Rule

Draw **every** mesh current in the **same direction** (clockwise is standard). Your single invariant for every loop is:
$$\sum V_{\text{drops}} = 0$$

Walk **clockwise** around the mesh you are solving for ($I_{\text{here}}$) and write one term for every component you pass through:

* **Resistor only in this mesh:** Always $+R \cdot I_{\text{here}}$.
* **Resistor shared with a neighbor mesh ($I_{\text{other}}$):** Always $+R(I_{\text{here}} - I_{\text{other}})$.
* **Voltage source:** Look strictly at the **first terminal you hit** as you walk clockwise.
  * Hit **$+$** first (a drop, $+$ to $-$) $\rightarrow +V_s$
  * Hit **$-$** first (a rise, $-$ to $+$) $\rightarrow -V_s$

> **Common pitfall:** When moving to Mesh 2, $I_2$ becomes $I_{\text{here}}$, so the shared resistor term must be $+R(I_2 - I_1)$.

**Example:** Walking clockwise around Mesh 1, you hit the $-$ terminal of a $10\text{ V}$ source, pass through a $2\ \Omega$ resistor, and pass through a $5\ \Omega$ resistor shared with Mesh 2:
$$-10 + 2I_1 + 5(I_1 - I_2) = 0$$

---

### Quick-Reference Cheat Sheet

| Method | Invariant | Own Resistor | Shared Element | Independent Source |
| :--- | :--- | :--- | :--- | :--- |
| **Nodal (KCL)** | $\sum I_{\text{leaving}} = 0$ | $+\dfrac{V_{\text{here}}}{R}$ (to GND) | $+\dfrac{V_{\text{here}} - V_{\text{other}}}{R}$ | Current out: $+I_s$<br>Current in: $-I_s$ |
| **Mesh (KVL)** | $\sum V_{\text{drops}} = 0$<br>*(all loops CW)* | $+R \cdot I_{\text{here}}$ | $+R(I_{\text{here}} - I_{\text{other}})$ | Hit $+$ first: $+V_s$<br>Hit $-$ first: $-V_s$ |

### Interpreting the Final Signs
* A negative node voltage (e.g., $V_1 = -3.5\text{ V}$) simply means that node is $3.5\text{ V}$ lower than reference ground.
* A negative mesh current (e.g., $I_2 = -0.4\text{ A}$) simply means the actual current flows $0.4\text{ A}$ **counter-clockwise** (opposite your drawn arrow).

---

## 2. Supernode & Supermesh Cases

Supernodes and supermeshes occur when an ideal source blocks your standard Ohm's Law equation. In both cases, the fix is identical: **bypass the source** to write one combined equation, then use the **source itself** to write a second constraint equation.

### Supernode (Voltage Source Between Two Non-Ground Nodes)
You cannot write the current through an ideal voltage source using Ohm's Law.
1. **Supernode KCL (Equation 1):** Enclose both nodes and the voltage source in a single bubble. Apply $\sum I_{\text{leaving}} = 0$ to every branch leaving the combined bubble. (The unknown current inside $V_s$ cancels out.)
2. **Constraint Equation (Equation 2):** Read the voltage difference directly from the source's terminals:
   $$V_{\text{at } (+)} - V_{\text{at } (-)} = V_s$$

**Example:** A voltage source $V_s$ connects $v_1$ ($+$ terminal) and $v_2$ ($-$ terminal), with $R_1$ from $v_1$ to ground and $R_2$ from $v_2$ to ground:
$$\frac{v_1}{R_1} + \frac{v_2}{R_2} = 0$$
$$v_1 - v_2 = V_s$$

### Supermesh (Current Source Shared Between Two Meshes)
You cannot write the voltage drop across an ideal current source using Ohm's Law.
1. **Supermesh KVL (Equation 1):** Mentally remove the shared current-source branch (and anything in series with it) and walk clockwise around the **combined outer loop**, applying $\sum V_{\text{drops}} = 0$. Keep each resistor multiplied by its own mesh current.
2. **Constraint Equation (Equation 2):** Compare the two clockwise mesh currents against the current source's arrow:
   $$I_{\text{with arrow}} - I_{\text{against arrow}} = I_s$$

**Example:** Mesh 1 (left, with a $4\text{ V}$ source and $1\ \Omega$ resistor) and Mesh 2 (right, with a $10\ \Omega$ resistor) share a $2\text{ A}$ current source pointing upward (with $I_2$, against $I_1$):
$$-4 + 1(I_1) + 10(I_2) = 0$$
$$I_2 - I_1 = 2\text{ A}$$

### Supernode vs. Supermesh Summary

| Technique | Trigger | Equation 1 (Bypass the Source) | Equation 2 (Constraint from Source) |
| :--- | :--- | :--- | :--- |
| **Supernode** | Voltage source between two non-ground nodes | KCL around the **combined bubble** ($\sum I_{\text{leaving}} = 0$) | $V_{\text{at } (+)} - V_{\text{at } (-)} = V_s$ |
| **Supermesh** | Current source shared between two meshes | KVL around the **combined outer loop** ($\sum V_{\text{drops}} = 0$) | $I_{\text{with arrow}} - I_{\text{against arrow}} = I_s$ |

---

## 3. No Common Ground Case (Single Bridge Between Isolated Circuits)

When two completely separate sub-circuits (Circuit A and Circuit B) are connected by **only a single branch**—with no shared ground and no second wire to provide a return path—**generalized KCL** dictates that the current through that single connecting branch **must be $0\text{ A}$**.

### Voltage Source as the Only Connection (Valid)
* **Current in the bridge:** $0\text{ A}$ (no return path).
* **Effect on internal currents/voltages:** None. You can solve Circuit A and Circuit B completely independently.
* **What the source does:** It fixes the potential difference between the two connected nodes ($V_A - V_B = V_s$). If you place a single reference ground in Circuit A, all node voltages in Circuit B are simply shifted by a fixed offset.

### Current Source as the Only Connection (Invalid)
* **The contradiction:** An ideal current source ($I_s \neq 0$) forces current into Circuit B, while KCL demands $0\text{ A}$ because there is no return path.
* **Result:** Mathematical contradiction ($I_s = 0$). The ideal circuit is invalid and has no solution.

### Isolated Circuits Summary

| Connecting Branch (Only Connection) | Current in Bridge | Valid Circuit? | How to Solve |
| :--- | :--- | :--- | :--- |
| **Voltage Source ($V_s$)** | $0\text{ A}$ | **Yes** | Solve A and B separately; use $V_A - V_B = V_s$ to relate their voltages to a single ground. |
| **Current Source ($I_s \neq 0$)** | Contradiction ($I_s = 0$) | **No** (KCL violation) | Cannot be solved in ideal lumped-element analysis; missing a return path. |