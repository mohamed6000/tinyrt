@echo off
SetLocal EnableDelayedExpansion

if NOT EXIST run_tree mkdir run_tree

rem cl main.c -nologo -Z7 -Od -GS- -Gs1000000000 -Isrc -TC -Ferun_tree/test.exe -Forun_tree/ /link /stack:0x100000,0x100000 -incremental:no -opt:ref -NODEFAULTLIB -SUBSYSTEM:CONSOLE kernel32.lib user32.lib


cl main.cpp -nologo -Z7 -Od -Oi -GS- -Gs1000000000 -Isrc -Ferun_tree/test.exe -Forun_tree/ /link /stack:0x100000,0x100000 -incremental:no -opt:ref -NODEFAULTLIB -SUBSYSTEM:CONSOLE kernel32.lib user32.lib