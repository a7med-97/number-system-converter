# Number System Converter

**CS101 – Introduction to Computer Systems** · Horus University – Egypt · Faculty of Artificial Intelligence · Section G-3

The program converts a number between **Decimal**, **Binary**, **Octal** and **Hexadecimal**, can show the conversion step by step, and rejects invalid input.

## Files

| File | What it is |
|---|---|
| `number_converter.cpp` | The main C++ program (console) |
| `index.html` | A web interface that uses the same conversion logic |

## Run the C++ program

```
g++ number_converter.cpp -o converter -static
./converter        (Windows: .\converter.exe)
```

Example: choose `1` (Decimal), enter `156` → Binary `10011100`, Octal `234`, Hex `9C`.

## How it works

1. **Any base → Decimal** (`toDecimal`): for every digit, `result = result × base + digit` (Horner's method). Each digit is checked against the base, and the number must stay under 10^18.
2. **Decimal → any base** (`fromDecimal`): repeated division by the base; the remainders, read from bottom to top, are the answer.

Converting through decimal means only two functions are needed for all 12 possible conversions.

## Team

| # | Name | Role |
|---|---|---|
| 1 | Mohanad Abdelaziz Mohamed | Team Leader |
| 2 | Ahmed Abdelbaky Ibrahim Abdelrahim | Member |
| 3 | Eslam Akram Khalil | Member |
| 4 | Menna Allah Attwa Abdelghafour | Member |

## AI usage

An AI assistant (Claude, by Anthropic) was used to help write the code, the report and the slides. The team reviewed, tested and understood all of the work.
