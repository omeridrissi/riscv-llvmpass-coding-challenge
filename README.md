# Build and Run instructions

This pass uses llvm-21

## Building CountInstructionsPass

```bash
mkdir -p build/
cd build/
cmake ..
make
```

## Running CountInstructionsPass with script (opt)

```bash
./run_pass.sh   # compiles test.c with -O1 by default
```
