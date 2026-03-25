# LLVH

This is a copy of LLVM libraries and headers that are used by Lepus.
The copy was made from https://github.com/llvm-mirror/llvm.git with
hash c179d7b006348005d2da228aed4c3c251590baa3 .


This was done like so:
```
git clone https://github.com/llvm/llvm-project.git
cd llvm-project
git checkout c1a0a213378a458fbea1a5c77b315c7dce08fd05
```

Some copied files were omitted because we don't use them
(like lit self-tests and examples).

## Other imports from v9.0.1

Support/JSON and Support/ToolOutputFile.

## Rename to LLVH

To avoid conflicts when linking with mainline LLVM, the namespace and include directories were
manually renamed to `llvh`. That left renaming some C public symbols. Unused files under `llvh-c/`
were removed and lastly a manual rename of the remaining global symbols was performed.