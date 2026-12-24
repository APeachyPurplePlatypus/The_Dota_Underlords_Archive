# Usage

All examples use `bytematch` for the program at `bytematch\target\release\bytematch.exe`.

## Terms

| Term | Meaning |
|---|---|
| Reference file | The existing `.dll` or `.exe` that your code is compared with. In the JSON output it is called `shipped`. |
| Object file | The `.obj` file that the compiler produces from one source file. |
| RVA | Relative virtual address: the position of a function or a piece of data, counted from the start of the loaded file. |
| Symbol | The name of a function or variable in an object file. C++ names are stored in an encoded form such as `?Add@@YAHHH@Z`. |
| Map file | A text file from the linker that lists the address of every symbol. |

## Commands

| Command | Purpose |
|---|---|
| `verify` | Compare one function with the function at a given RVA |
| `scan-obj` | Search the reference file for matches of all functions in one or more object files |
| `scan-pe` | The same search for a linked `.dll` or `.exe` |
| `disasm` | Show the disassembly of a function in the reference file |
| `packet` | Show the disassembly together with the functions it calls and the data it uses |
| `xrefs` | Find every place that refers to an address or a text |
| `audit-pdata` | Show statistics about the function table of a file |

`bytematch <command> --help` lists the options of a command. Add `--json` for output that other programs can read.

## Choosing the reference file

`--module` takes a path. If you work with the same files often, set the folder once and pass only the file name:

```bat
set BYTEMATCH_REFERENCE_DIR=C:\path\to\files
bytematch disasm --module reference.dll --rva 0x1040
```

The option `--reference-dir` does the same for a single call.

## Comparing an object file

```bat
bytematch verify --module reference.dll --rva 0x1040 --obj my_function.obj --sym MyFunction
```

`--sym` accepts the full symbol or a part of it, as long as only one function fits.

## Comparing a linked file

With link-time optimisation (`/GL` and `/LTCG`), the linker generates the final code, so an object file is not enough. Link your code into a DLL with a map file and compare that:

```bat
cl /c /O2 /GL my_function.cpp
link /DLL /NOENTRY /LTCG /EXPORT:MyFunction /MAP:my_build.map /OUT:my_build.dll my_function.obj
bytematch verify --module reference.dll --rva 0x1040 --pe my_build.dll --map my_build.map --sym MyFunction
```

## Checking what the function refers to

A call instruction contains the distance to the called function. That distance differs between two builds even if both call the same function, so by default it is ignored. With `--strict-refs` the tools also check that calls and data references lead to the right place.

For this they need a symbol file that says where each function or variable is in the reference file:

```json
{
  "symbols": {
    "?CountLetters@@YAHPEBD@Z": { "rva": "0x1000" }
  }
}
```

```bat
bytematch verify --module reference.dll --rva 0x1040 --obj my_function.obj --sym MyFunction --strict-refs --symbols symbols.json
```

Without `--symbols`, the file `data\symbols\<file name>.json` is used, for example `data\symbols\reference.dll.json`. Set `BYTEMATCH_DATA_DIR` or pass `--data-dir` to use another folder than `data`.

A reference that is missing from the symbol file is counted in `refs_unresolved`. It is not treated as an error, so check that number before you rely on a result.

## Labels in the disassembly

`disasm`, `packet` and `xrefs` can show your own labels next to addresses. Put them into `data\labels\<file name>.json`. Each entry holds the RVA as a decimal number, the size in bytes, a category and a name or `null`:

```json
{
  "functions": [
    [4096, 32, "text", "CountLetters"],
    [4160, 48, "text", null]
  ]
}
```
