# Exercise Session 7, Homework

Do these after Exercises 1-3, in [`instructions.md`](instructions.md). Write answers in the
`_Answer:_` blocks. Commit this file and your `.cpp` file.

Both exercises use one starter, [`code/fraction_unary.cpp`](code/fraction_unary.cpp). It
has the `Fraction` class from Exercise 3, without `+=`, `+` and `*`. It has a non-member
`operator==`, as an example. You need no hardware. The Serial Monitor shows the output.

---

## Exercise 4: Unary operators

**Goal:** Add `-`, `++` and `--` to `Fraction`, in the prefix and postfix forms.

In `main()`, `f` is a `Fraction`: `Fraction f {3, 4};`.

A unary member operator has no parameter: `Fraction operator-() const`.

- Prefix `++f`: `Fraction& operator++()`. Returns `*this`.
- Postfix `f++`: `const Fraction operator++(int)`. The `int` is a dummy, never used. It
  copies `*this`, calls `++(*this)` and returns the copy.

Adding 1 to `a/b` gives `(a + b)/b`.

### Instructions

1. Create a project `fraction_unary`. Copy in
   [`code/fraction_unary.cpp`](code/fraction_unary.cpp).
2. Fill in TODO 1. `operator-` is `const`: `-f` gives a new `Fraction` and leaves `f` as
   it is.
3. Read the prefix `++`. Fill in TODO 2: the prefix `--`, the same way.
4. Read the postfix `++`. Fill in TODO 3: the postfix `--`, the same way.
5. Fill in TODO 4. Open the Serial Monitor, build and run. Fill in the table.

| Line | Your output |
|---|---|
| `-f`, then `f` | -3/4|
| `++f`, then `f` | 7/4|
| `f++`, then `f` | 7/4|
| `--f`, then `f` | 7/4|
| `f--`, then `f` | 7/4|

### Checklist

- [ ] TODO 1-4 filled in; the table filled in
- [ ] `-f` leaves `f` as it is
- [ ] The postfix forms use the prefix forms

**Why does `f++` show the old value? Why must postfix return a copy, not a reference?**

> _Answer:_ Postfix returns the value before incrementing. It must return a copy because the original object changes, returning a reference would show the updated value instead.
>

**Why is `operator-` `const`, but `operator++` is not?**

> _Answer:_ Unary minus creates a new fraction without modifying the original, so it is const, increment modifies the original so it cannot be const.
>

**Add `show("f   = ", Fraction {1, 0});` and run. What do you get? Why does `reduce()` not
stop it? How could the constructor protect the class?**

> _Answer:_ 1/0, reduce() doesn't prevent this because std::gcd(1, 0) returns 1, so no division by zero occurs during reduction. The constructor should validate that the denominator is not zero.
>

**Attached file(s):**

> _Filename:_ fraction_unary
>

*Read more (optional): Beginning C++17, Chapter 12 ("Overloading Unary Operators",
"Overloading the Increment and Decrement Operators").*

---

## Exercise 5: Print with `<<`

**Goal:** Print a `Fraction` with `std::cout << f`.

The left operand is `std::cout`, so `operator<<` must be a non-member:

```cpp
std::ostream& operator<<(std::ostream& stream, const Fraction& fraction);
```

It uses the public `numerator()` and `denominator()`, like the non-member `operator==` in
the starter.

### Instructions

1. Keep working in `fraction_unary.cpp`.
2. Fill in TODO 5. Write it like `operator==` above it. Write into `stream`, not into
   `std::cout`. Return `stream`.
3. Fill in TODO 6. Build and run.
4. In `show()`, replace `fraction.print()` with `<<`. Then delete `print()` from the class.
   Build and run. The output must not change.

### Checklist

- [ ] TODO 5 and 6 filled in
- [ ] `show()` uses `<<`; `print()` is gone
- [ ] Same output as before

**Change `operator<<` to return `void` and build. What is the error for TODO 6? Why?
Then change it back.**

> _Answer:_ The chained output fails to compile because the next << operation needsd the stream returned by the previous operation.
>

**Why does `operator<<` write into `stream`, not into `std::cout`?**

> _Answer:_ It works with any output stream, inculding std::cout and file streams. it also allows chaining multiple << operations.
>

**Attached file(s):**

> _Filename:_ fraction_unary
>

---

*Read more (optional): Beginning C++17, Chapter 12 ("Overloading the << Operator for
Output Streams", "Member vs. Nonmember Functions").*
