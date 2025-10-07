@echo off
SetLocal EnableDelayedExpansion

if NOT EXIST run_tree mkdir run_tree

rem gcc main.c -g3 -std=gnu99 -fgnu89-inline -Wall -Wextra -Isrc -o run_tree/test.exe -mno-stack-arg-probe -ffreestanding -nostdlib -fno-builtin -mconsole -lKernel32 -lUser32 -Xlinker --stack=0x100000,0x100000


gcc main.cpp -g3 -std=c++11 -Wall -Wextra -Isrc -o run_tree/test.exe -mno-stack-arg-probe -ffreestanding -nostdlib -fno-builtin -mconsole -lKernel32 -lUser32 -Xlinker --stack=0x100000,0x100000