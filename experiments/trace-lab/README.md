# Between the brackets

A standalone, original C++17 frontend for stepping through the repository’s [iterative Java binary search](../../JAVA/BINARY%20SEARCH/binary_search.java). Each frame shows the inclusive interval **before** a comparison, the midpoint index, and the next boundary update. Six teaching examples cover a successful interior match, a gap, a left-edge match, a singleton miss, an empty input, and a duplicate match. These are hand-authored arrays, not copied judge inputs or claims of new algorithmic research.

```sh
lab=experiments/trace-lab
c++ -std=c++17 -O2 -Wall -Wextra -Werror "$lab/trace.cpp" -o /tmp/dsa-trace
/tmp/dsa-trace --self-test
/tmp/dsa-trace "$lab/template.html" /tmp/dsa-trace-pages
cd /tmp/dsa-trace-pages && python3 -m http.server 8782 --bind 127.0.0.1
```

Open http://127.0.0.1:8782/. Pick left, right, or return this index before seeing the decision. Wrong choices explain the same actual transition without advancing. You can also reveal without guessing. The duplicate example finds index 2 even though index 1 holds the same value. Steps are normal links so the URL is shareable when hosted and Back works without a script. The visualization uses text as well as color to distinguish candidates. This preview does not modify or run the study repo’s Java, Python or JavaScript solutions.

Check all page links and end states after building:

```sh
python3 experiments/trace-lab/check_links.py /tmp/dsa-trace-pages
```
