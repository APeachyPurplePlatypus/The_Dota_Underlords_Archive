# How it works

## What is compared

Two builds of the same source code are rarely identical, even with the same compiler. The linker writes addresses into the code, and these depend on where everything ends up in the file. The tools therefore separate two kinds of bytes:

- **Address fields** that the linker fills in, such as the target of a call. They are skipped, or checked separately with `--strict-refs`.
- **All other bytes**: instructions, registers, constants, stack positions and jumps inside the function. These must be identical.

For an object file, the compiler lists the position of every address field. A linked file has no such list, so the tools decode the instructions and accept only fields that are certain to be addresses. Anything doubtful is compared like an ordinary byte. A real match can be missed this way, but a difference is not hidden.

## Special cases

- **Split functions.** The compiler can divide one function into several pieces. The tools compare all pieces that lie next to each other as one function, so a match of the first piece alone does not count.
- **Switch tables.** Tables of jump targets inside the code are compared entry by entry, relative to the start of the function.
- **Thread-local variables.** Their offsets are skipped only where the code demonstrably reads thread-local storage.

## Reference checks

With `--strict-refs`, each address field is followed to its target:

| Target | Check |
|---|---|
| Text or constant | The contents must be the same |
| Function from another DLL | The name of the imported function must be the same |
| Table of virtual functions | The class name stored in the reference file must fit |
| Anything else | The address must agree with the symbol file |

## Two independent tools

`bytematch` uses the `iced-x86` library to decode instructions. `tools/recheck.py` has its own decoder and its own file readers. If the two disagree, one of them has a mistake or does not support an instruction. Treat a function as matching only if both agree.
