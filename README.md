# Boboge-CTL
Contest Template Library for Boboge

forked from Contest Template Library for the ETH ICPC team lETHargy

Generated with KACTL's setup

## Finding a copying error

The two gray digits next to each C++ line check the prefix from the start
of that listing through the line itself. Put just the copied listing in
`code.cpp`. Keep source line breaks and count a wrapped line only once.

```sh
cd content/contest
sh hash-line.sh hash-cpp.sh code.cpp
```

This prints each line with its two-digit prefix checksum and a single
space before the original code. Compare the middle row with the PDF.
If it matches, look below it. Otherwise search up to and including that
row. Short checksums can collide, so recheck the full six digits with
`sh hash-cpp.sh < code.cpp` after editing. Both checks ignore comments
and whitespace.
