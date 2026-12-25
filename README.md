# Monotone Response Envelope

Fit a nondecreasing response to weighted synthetic measurements and report pooled blocks.

![Output from the bundled sample run](docs/demo.webp)

## Run

Use a C++20 compiler such as Clang, GCC, or Microsoft C++.

```sh
mkdir -p bin
c++ -std=c++20 -O2 -o bin/monotone-response main.cpp
./bin/monotone-response sample.tsv
```

Rows are ordered low to high by the independent variable. Put the measured response and its positive weight in each row. Use unit weights when all readings count equally. Pool-adjacent-violators regression merges neighboring blocks until their weighted means are nondecreasing, minimizing weighted squared error. The report lists inclusive one-based row ranges. On Windows, use a Developer Command Prompt with `mkdir bin` and `cl /nologo /std:c++20 /EHsc /Fe:bin\monotone-response.exe main.cpp`.

Run `python check.py` with Python 3.11 or newer to verify the sample and invalid-input behavior.

## Descending response

Run monotone-response --decreasing sample.tsv for a weighted nonincreasing fit. Default mode remains nondecreasing. Separate the two input fields with a tab.
