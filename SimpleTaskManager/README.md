# SimpleTaskManager
C++20 CLI task manager with CSV persistence.

## Build
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Examples
```
./build/taskmgr add "Read paper" --due 2025-09-20 --priority high --tags ai,ml
./build/taskmgr list --sort due --status open
./build/taskmgr done 1
./build/taskmgr rm 1
```