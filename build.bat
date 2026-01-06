@echo off

clang ^
	-I ./vendor/minifb/include ^
	-I ./vendor/minifb/src ^
	./src/main.c ^
	./vendor/minifb/src/*.c ^
	./vendor/minifb/src/windows/*.c ^
	-lgdi32 ^
	-luser32 ^
	-lwinmm ^
	-o out.exe

out.exe

