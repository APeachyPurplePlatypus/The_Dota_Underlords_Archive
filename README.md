# bytematch

bytematch answers one question: **does this C++ function compile to exactly the same machine code as a function in an existing Windows program?**

You give it a compiled function and the position of a function in an existing 64-bit `.dll` or `.exe` file. It compares the two byte by byte and reports a match or the first difference.

This is useful when you

- rewrite lost source code and want proof that the new code behaves like the old program,
- check whether two compiler versions or compiler options produce the same code,
- want to confirm that a build is reproducible.

The repository contains two separate comparison tools. They share no code, so a mistake in one is likely to be caught by the other.

| Tool | Language | Use |
|---|---|---|
| `bytematch` | Rust | Fast comparison, search across whole files, disassembly |
| `tools/recheck.py` | Python, no extra packages | Independent second check of a single function |

## Requirements

- Windows, 64-bit
- A current stable version of [Rust](https://www.rust-lang.org/tools/install)
- Python 3.10 or newer (tested with 3.13)
- Visual Studio or the Visual Studio Build Tools, with the C++ workload

## Quick start

1. Open the **x64 Native Tools Command Prompt for VS** from the Start menu. It makes the Microsoft compiler available as `cl`.
2. Go to the folder that contains this file and build the tool:

   ```bat
   cargo build --release --manifest-path bytematch/Cargo.toml
   ```

3. Run the example:

   ```bat
   python example/run_example.py
   ```

The example builds a small DLL and compares two versions of its source code with it. One is the original, the other has a single changed condition. The output is:

```text
bytematch  greeting.cpp          match
bytematch  greeting_changed.cpp  no match
recheck    greeting.cpp          match
recheck    greeting_changed.cpp  no match
```

## Compare your own function

You need three things:

- the **reference file**: the existing `.dll` or `.exe`,
- the **address** of the function in it, as an offset from the start of the loaded file (its *relative virtual address*, or RVA),
- your **object file**: the `.obj` that the compiler produces from your source code.

```bat
cl /c /O2 /Fomy_function.obj my_function.cpp
bytematch\target\release\bytematch.exe verify --module C:\path\to\reference.dll --rva 0x1040 --obj my_function.obj --sym MyFunction
python tools\recheck.py --module C:\path\to\reference.dll --rva 0x1040 --obj my_function.obj --sym MyFunction
```

Both tools end with exit code 0 for a match and 1 for a difference or an error.

If you do not know the address, search the whole reference file for functions that match your object file:

```bat
bytematch\target\release\bytematch.exe scan-obj --module C:\path\to\reference.dll --obj my_function.obj
```

See [docs/usage.md](docs/usage.md) for all commands and [docs/how-it-works.md](docs/how-it-works.md) for what is compared and what is not.

## Limits

- Only 64-bit x86 Windows files are supported.
- The reference file must contain the function table (`.pdata`) that 64-bit Windows programs normally have. Very small functions that call nothing are not listed there and cannot be checked by address.
- A match shows that the machine code is the same. It does not show that the source code is the same: different source code can compile to identical code.

## Legal note

Use these tools only with files you are allowed to analyse. This repository contains no third-party programs or code taken from them.
