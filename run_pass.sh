# Generate IR without optnone
clang -O1 -S -emit-llvm test/test.c -o test.ll

opt -load-pass-plugin=./build/CountInstructions.so \
    -passes=count-instructions -debug-pass-manager \
    -S test.ll -disable-output
