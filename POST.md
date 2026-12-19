# How Our _printf Parses a Format String

## Introduction

Our Holberton School project implements a subset of C’s `printf» in a function called `_printf». The parser in `_printf.c» walks the format string and selects an output helper. The helpers in `output.c» write characters, strings, and signed integers to standard output. This review examines the implementation at [commit `9aebc76»](https://github.com/ALjorymg77/holbertonschool-printf/commit/9aebc764206e6a6f64a212f9ec538d83d43d9197).

## Focus Area

I chose format parsing because the parser decides what to print, which argument to read, and how many bytes to count. For example, in `_printf("Hello %s!", "Jory")», `%s» reads one string argument and the function returns `11». A doubled percent sign, `%%», emits one percent sign without reading an argument. That difference matters when another conversion follows.

## AI Prompt

```text
Review the attached codebase for my Holberton _printf project.

Review the entire codebase for code structure and readability, logical correctness,
memory safety and low-level C concerns, edge cases and undefined behavior, and
efficiency and architectural decisions.

My focus area is format parsing. Trace how _printf handles ordinary characters,
%s, %%, unsupported specifiers, and a trailing % at the end of the format string.
Explain when the parser consumes an argument and how it counts printed characters.

For each finding, cite the file and function, explain the evidence, and suggest
a small test I can use to verify it. Mark any claims you cannot verify from the
code or project requirements.

Act as a code reviewer only. Provide findings and verification ideas without
rewriting, optimizing, or fixing the code.
```

## Summary of AI Feedback

Claude traced the parser’s handling of ordinary characters, supported conversions, literal percent signs, and unsupported specifiers. It observed that `_printf» uses the position of the format pointer to distinguish normal termination from an error. The review also pointed out that `print_char» writes one byte per call and that the eight existing smoke tests check return counts.

## Critical Evaluation

**Argument consumption.** An independent test confirmed that `_printf("%y%s", "S")» printed `%yS» and returned `3». The unsupported `%y» left the string argument available for `%s». Another test confirmed that `_printf("%%%c", 'Z')» printed `%Z» and returned `2». These results establish how the reviewed implementation advances through the format string. Whether the unsupported-specifier behavior meets the assignment depends on the project specification.

**Trailing percent sign.** `_printf("abc%")» printed `abc» and returned `-1». The earlier bytes had already reached standard output when the parser detected the trailing percent sign. Claude’s observation about the format pointer is a maintainability concern. The error test on the final `%c» correctly returned `-1» in the reviewed version.

**Partial output.** Claude’s closed-stdout test established failure on the first write. To check partial output, a separate test forced the second write to fail during `_printf("%s", "xyz")». The function printed `x» and returned `-1». This exposes a gap in the existing return-count checks. Tests that compare both the output bytes and the return value would distinguish a complete failure from partial output followed by an error.

## Reflection on AI as a Reviewer

Claude helped trace the parser and identify inputs worth testing. Its findings were easiest to assess when they pointed to a specific branch and stated which behavior had been observed. The write-failure example showed me how a test can confirm an error while leaving the timing of that error unresolved.

## Conclusion

I would use AI to identify edge cases and propose tests during a C code review. I would treat each finding as provisional until the source code, a test that exercises the relevant path, and the project requirements support it.
