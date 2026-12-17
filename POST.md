# Reviewing Numeric Conversion in a Custom C printf

**Khaled Aldeaij — Holberton School**

## The project

This individual AI-assisted review builds on our team implementation of printf in C. The project supports characters, strings, signed integers, binary, unsigned decimal, octal and hexadecimal. The main function reads the format string and sends each conversion to the appropriate helper.

The focus of this review is numeric conversion: how numbers become printable characters and how the code handles unusual inputs.

## What the AI review found

The unsigned conversion helper repeatedly divides a number by its base and stores the remainder as a digit. The original helper did not validate the base. Although the current dispatcher supplies valid bases, an invalid direct call could cause division by zero, a loop that does not make progress, or an out-of-bounds digit lookup.

Another finding was the fixed 12-byte array in the signed conversion. It works for a typical 32-bit integer, but the other conversion helpers already calculate their buffer size from the integer width.

The review also identified something that was already correct: the signed conversion avoids directly negating INT_MIN. This is important because the positive magnitude of INT_MIN may not fit in a signed int.

## Changes made

The unsigned helper now rejects bases below 2 or above 16. The signed conversion buffer now uses sizeof(unsigned int) * CHAR_BIT instead of a fixed size. These are small changes that preserve the existing design and supported conversions.

## Testing

The planned checks cover zero, INT_MIN, INT_MAX, UINT_MAX, binary output, octal output, uppercase and lowercase hexadecimal, and invalid bases passed directly to the helper. Both output and return values should be checked.

The changes were reviewed against the source with AI assistance. Runtime test results have not yet been recorded, so this article does not claim that the tests or the Holberton checker passed.

## Conclusion

AI-assisted review can help identify assumptions that are easy to miss when reading familiar code. In this case, the main improvements are input validation and a more portable buffer size. The existing safe handling of INT_MIN was preserved.

A useful review distinguishes an actual failure from a potential risk and verifies suggestions against the implementation before changing it.
