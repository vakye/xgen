#!/bin/bash

if [ ! -d build ]; then
    mkdir -p build;
fi

SourceFile="tests/test_linux.c"
OutputFile="build/xgen_test"

CompileFlags=" \
    -g \
    -O0 \
    -ffreestanding \
    -fno-stack-protector \
    -fpie \
    -std=c11 \
    -nostdlib \
    -Wall -Wextra -Wpedantic -Werror \
    -Wno-unused-parameter \
    -Wno-unused-variable \
    -Wno-unused-function \
    -o $OutputFile"

LinkFlags=" \
    -fuse-ld=lld \
    -Wl,-nostdlib \
    -Wl,-entry,EntryPoint"

clang $CompileFlags $LinkFlags $SourceFile

