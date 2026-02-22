#  My Solution to the 1 Billion Lines Challenge

## Description

A while ago, I stumbled upon people talking about this challenge, so I decided to try solving it myself whitout looking at any other solutions. Obviously, this isn't the most performant solution, it’s just my attempt to push my knowledge and learn more.

## Compilation

I compile with:

```bash
cc -O2 -o main main.c -std=c11
```

*Using `-O2` significantly improves performance.*

## Usage

```bash
./main input_file.txt
```

##Performance

Processed 1 billion rows in ~47 seconds on my machine:

- CPU: AMD Ryzen 5 5600X (12) @ 4.65 GHz
- RAM: 32GB DDR4

Results are approximate and will vary on different hardware.
