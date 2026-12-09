**Preface**

* Full-Scale **Virtual Machine Translator** for Project **7&8**, **Nand2Tetris** ("*The Elements of Computing Systems*" by Noam Nisan and Shimon Schocken). Written with C++17.

**Architecture**

[.vm File(s)] -> VMParser (Tokenizer) -> CodeWriter (Hack Asm Code Emitter) -> [.asm Output]

* **Main.cpp** -> Handles CLI argument parsing, std::filesystem directory traversal, and bootstrap initialization.
* **VMParser.h** -> Erases comments/whitespaces, tokenizes the VM code instructions into command types. (ARITHMETIC, PUSH, POP, LABEL, GOTO, IF, FUNCTION, CALL, RETURN)
* **CodeWriter.h** -> Emits Hack Assembly instructions from parsed VM code instructions, manages stack frame generation&teardown and handles register allocation.

/--------**Usage & Build**--------/

**Compilation**
*g++ -std=c++17 -O2 Main.cpp -o VMTranslator*

**Prerequisites**
* A C++17 compatible compiler (g++, clang++, or MSVC)

/---**Executing the Program**---\

**Translating a single .vm file** (**No Bootstrap**)

./VMTranslator.exe "*path/to/xxx.vm*" -> *path/to/xxx.asm*

**Translating a Directory of .vm files** (**Includes *Sys.init* Bootstrap**)

./VMTranslator.exe "*path/to/ABC*" -> *path/to/ABC.asm*

**Verification and Stress testing**

----*Official test files*----
* StaticsTest -> Passed
* SimpleFunction -> Passed
* NestedCall -> Passed
* FibonacciElement -> Passed
* BasicLoop -> Passed
* FibonacciSeries -> Passed
* SimpleAdd -> Passed
* StackTest -> Passed
* BasicTest -> Passed
* PointerTest -> Passed
* StaticTest -> Passed
----*Custom test files*----
* MultSquare -> Passed
* SumLoop -> Passed
* Ackermann -> Haven't tested yet

**Acknowledgments & License**
* This project is licensed under the **MIT License** — see the LICENSE file for details.
* Course architecture and benchmark test scripts belong to Noam Nisan and Shimon Schocken's *The Elements of Computing Systems* (Nand2Tetris).
