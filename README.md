# chip8

Chip8 intrepreter.

# usage

> [!Note]
> As for now only raylib is present as a backend.

```console
$ make
$ ./chip8 <path/to/rom>
```

## opcode refrence card

```txt
00E0  CLS          Clear screen
00EE  RET          Return from subroutine
0NNN  SYS          System call (ignored)

1NNN  JP  NNN      Jump to address
2NNN  CALL NNN     Call subroutine
3XNN  SE  Vx, NN   Skip if Vx == NN
4XNN  SNE Vx, NN   Skip if Vx != NN
5XY0  SE  Vx, Vy   Skip if Vx == Vy
6XNN  LD  Vx, NN   Vx = NN
7XNN  ADD Vx, NN   Vx += NN

8XY0  LD  Vx, Vy   Vx = Vy
8XY1  OR  Vx, Vy   Vx |= Vy
8XY2  AND Vx, Vy   Vx &= Vy
8XY3  XOR Vx, Vy   Vx ^= Vy
8XY4  ADD Vx, Vy   Vx += Vy, VF = carry
8XY5  SUB Vx, Vy   Vx -= Vy, VF = NOT borrow
8XY6  SHR Vx       Vx >>= 1, VF = old bit 0
8XY7  SUBN Vx, Vy  Vx = Vy - Vx, VF = NOT borrow
8XYE  SHL Vx       Vx <<= 1, VF = old bit 7

9XY0  SNE Vx, Vy   Skip if Vx != Vy
ANNN  LD  I, NNN   I = NNN
BNNN  JP  V0, NNN  PC = NNN + V0
CXNN  RND Vx, NN   Vx = rand() & NN

DXYN  DRW Vx, Vy, N  Draw sprite at (Vx,Vy), N rows

EX9E  SKP Vx       Skip if key Vx pressed
EXA1  SKNP Vx      Skip if key Vx not pressed

FX07  LD  Vx, DT   Vx = delay timer
FX0A  LD  Vx, K    Wait for key, Vx = key
FX15  LD  DT, Vx   DT = Vx
FX18  LD  ST, Vx   ST = Vx
FX1E  ADD I, Vx    I += Vx
FX29  LD  F, Vx    I = font address for Vx
FX33  BCD Vx       Store BCD of Vx at [I..I+2]
FX55  LD  [I], Vx  Store V0..Vx at [I..I+X]
FX65  LD  Vx, [I]  Load V0..Vx from [I..I+X]
```

## links

- [write-a-chip-8-emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
