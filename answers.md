# Which registers contain arguments to functions? For example, which register holds 13 in main's call to printf?

> a0 holds the address of the format string
> a1 holds 12
> a2 hold 13

# Where is the call to function f in the assembly code for main? Where is the call to g? (Hint: the compiler may inline functions.)

> `f` and `g` were both inlined

# At what address is the function printf located?

> 658

# What value is in the register ra just after the jalr to printf in main?

> `pc` + 4

```c
unsigned int i = 0x00646c72;
printf("H%x Wo%s", 57616, &i);
```

# What is the output?

# If the RISC-V were instead big-endian what would you set i to in order to yield the same output?

> 0x 00 64 6c 72 (little endian)
> 0x 72 6c 64 00 (reversed to big endian)
> 0x726c6400 <-

# Would you need to change 57616 to a different value?

> No, bc it is a literal, so it would already be internally represented in big-endian.

# In the following code, what is going to be printed after 'y='? (note: the answer is not a specific value.) Why does this happen?

```c
printf("x=%d y=%d", 3);
```

> Whatever value is stored in register `a2` bc it wasn't explicitly set.
