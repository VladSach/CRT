# Chaos Ray Tracer
## Homework 13 - Optimizations 01
All tests were run on `AMD Ryzen 9 6900HS` with 8 cores. Compiled with `MSVC 19.44.35225`.

| Optimization       | Render time in seconds |
| :----------------: | ---------------------: |
| Build in debug*    |                 6495.2 |
| Build in release** |                  313.8 |
| Buckets rendering  |                   32.1 |
| Bouding boxes      |                   26.4 |

*: `/EHsc /W4 /Z7 /std:c++17`
**: `/O2 /EHsc /std:c++17`
