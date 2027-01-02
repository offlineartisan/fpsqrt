# One fixed-point square root digit

For all unsigned 32-bit values of `old`, `candidate`, `r` and `t`, the model selects `candidate` when `r >= t`. Otherwise it selects `old`. This covers the unsigned choice, including equality. It leaves the full recurrence, compiler behavior and native C implementation outside the proof.

The separate C drivers in `followup/` time the public functions, check results against adjacent squares and compare the Rattle step with C.

## Check the proof

Use x86-64 Linux with AVX2. Place a [Rattlecage checkout](https://github.com/offlineartisan/rattlecage/tree/3225c5de77a8f5fb70d40fee70f8457b60d583ff) named `rattlecage` beside this repository. Follow its [toolchain instructions](https://github.com/offlineartisan/rattlecage/blob/3225c5de77a8f5fb70d40fee70f8457b60d583ff/README.md#building-the-toolchain) first. From this repository's root on the proof branch, run the following commands with Bazel 9.3.1.

```sh
cd rattle_opt
bazel build //:steps
bazel test //:steps_test
bazel build //:libsteps.so
```

The first build checks the step theorem. The test runs the examples. The final build produces a shared library for native comparisons. The theorem does not cover the specialized shared object or the C patch.
