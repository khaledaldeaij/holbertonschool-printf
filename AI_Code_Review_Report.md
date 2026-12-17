# AI-Assisted Code Review — Numeric Conversion

**Reviewer: Khaled Aldeaij**

## Scope and architecture

This individual review builds on the original team printf implementation. The entry point in _printf.c scans the format, initializes and closes the variadic list, and dispatches conversions. main.h declares the interface. print_binary.c converts unsigned values to binary; print_unsigned.c handles decimal, octal and hexadecimal. The signed conversion is in _printf.c. The project uses write rather than the standard printf implementation and retains the existing supported specifiers and GNU89 target.

## AI-assisted findings and source verification

- High priority: print_unsigned originally performed modulo and division by base without validation. Base zero would cause undefined behavior, base one could prevent progress and bases above 16 could index beyond the digit table. Existing dispatcher calls use valid bases, so this is a defensive improvement rather than a demonstrated failure of normal _printf calls.
- Low priority: the signed conversion used a fixed 12-byte digit array. It is sufficient for conventional 32-bit int, but ties the implementation to an assumed width. The unsigned and binary helpers already use sizeof(unsigned int) * CHAR_BIT.
- Correct existing behavior: the signed conversion avoids directly negating INT_MIN by using -(number + 1) followed by an unsigned increment. The do-while loops also ensure that zero produces one digit.
- Outside the primary scope: write return values are unchecked, and variadic argument types must match their specifiers. The format and string NULL checks are already present. No dynamic allocation is used.

## Implemented improvements

1. Reject bases outside 2 through 16 in print_unsigned before arithmetic or digit indexing.
2. Include limits.h and size the signed digit buffer using the integer bit width, consistent with the other conversion functions.

The existing valid conversion behavior is intended to remain unchanged. The original team authorship is retained.

## Verification

Compile with gcc -Wall -Wextra -Werror -pedantic -std=gnu89 and a separate test main. Compare output and return counts for zero, INT_MIN, INT_MAX, UINT_MAX, binary 1024, octal and both hexadecimal cases. Directly exercise the unsigned helper through a variadic test wrapper with bases 0, 1 and 17; expect -1 and no output. Test base 2 and 16 as valid boundaries.

Runtime verification: PASS on Linux using GCC with -Wall -Wextra -Werror -pedantic -std=gnu89 -fsanitize=undefined. Source logic was copied from the repository into a local test directory (formatting and comments were condensed; direct cloning was unavailable). A combined conversion test produced 0|-2147483648|2147483647|4294967295|10000000000|100|ff|FF with return count 57. Direct helper calls with bases 0, 1 and 17 returned -1 without output; base 2 with value 5 produced 101 (count 3), and base 16 with value 255 produced ff (count 2). Output and counts matched automated assertions; no UBSan diagnostics appeared. Betty and the official Holberton checker were not available. These are AI-assisted local test results, not a claim of personal manual testing.

## Reflection prompts for the individual reviewer

Confirm the findings against the source, reproduce the tests and confirm the recorded results. Consider why a defensive helper check is useful even when current callers are valid, and why a correct INT_MIN implementation should be preserved rather than rewritten.
