# 🔍 C Lexical Analyzer

A **Lexical Analyzer implemented in C** that scans a C source file, identifies individual tokens, classifies them into different categories, and performs basic syntax-related error checks.

---

## 📌 Project Overview

Lexical Analysis is the first phase of the compiler process. It involves reading source code, identifying meaningful tokens, and classifying them into appropriate categories.

This project implements a basic lexical analyzer that accepts a C source file as input, analyzes its contents, classifies tokens, and detects selected syntax-related errors.

## ✨ Features

- **Preprocessor Directives:** Identifies preprocessor lines beginning with `#`.
- **Keyword Recognition:** Identifies reserved keywords in C.
- **Identifier Detection:** Recognizes variable and function names.
- **Constant Identification:** Detects numeric, character, and string constants.
- **Operator Recognition:** Identifies arithmetic, relational, logical, and assignment operators.
- **Special Symbol Detection:** Recognizes brackets, braces, parentheses, semicolons, and other special symbols.
- **Token Classification:** Scans source code and displays tokens according to their categories.
- **Error Detection:** Identifies missing semicolons and unmatched opening or closing brackets.

## 🛠️ Technologies & Concepts

![C](https://img.shields.io/badge/Language-C-blue?style=flat-square&logo=c)
![Platform](https://img.shields.io/badge/Platform-Linux-orange?style=flat-square&logo=linux)
![Status](https://img.shields.io/badge/Status-Completed-success?style=flat-square)

- C Programming
- String Handling
- Arrays and Pointers
- File Handling
- Tokenization
- Pattern Recognition
- Basic Error Detection
- Modular Programming

## 📁 Project Structure

```text
Lexer/
│
├── main.c
├── lexer.c
├── lexer.h
│
├── .gitignore
└── README.md
```

## ⚙️ Compilation

Clone the repository:

```bash
git clone https://github.com/navyaprakash-bit/Lexer.git
cd Lexer
```

Compile the source files:

```bash
gcc -Wall -Wextra main.c lexer.c -o lexer
```

## ▶️ Execution

```bash
./lexer
```

Provide a C source file as input when prompted by the application.

## 📤 Example Token Classification

| Input Token | Classification |
|---|---|
| `int` | Keyword |
| `main` | Identifier |
| `42` | Numeric Constant |
| `+` | Operator |
| `"Hello"` | String Constant |
| `;` | Special Symbol |

## 🎯 Learning Outcomes

- Understanding the role of lexical analysis in compiler design.
- Learning how source code is broken into individual tokens.
- Implementing token recognition and classification using C.
- Working with strings, arrays, pointers, and file handling.
- Understanding basic syntax-related error detection.
- Developing a modular C application.

## 👩‍💻 Author

**Navya Prakash**

Electronics & Instrumentation Engineering  
Emertxe Embedded Systems Training

---

⭐ *A hands-on compiler-design project focused on lexical analysis, token classification, and basic error detection using C.*
