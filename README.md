# ParserXML

A small C++17 reader for worksheet data inside XLSX files. I built it to understand how Excel stores cells and how a lexer turns XML into tokens a parser can work with.

An XLSX file is a ZIP archive. The demo reads two extracted XML files: the worksheet and its shared string table. It resolves shared text and prints cell addresses and values.

## Build and run the example

Run these commands from the repository root with a C++17 compiler:

```sh
mkdir -p build
c++ -std=c++17 main.cpp Parser/sources/cpp/*.cpp -o build/parserxml
./build/parserxml
```

The example output is:

```text
A1: Day
A2: Monday
B2: 42
```

To try another worksheet that uses shared strings, extract the archive first and pass both paths:

```sh
./build/parserxml extracted/xl/worksheets/sheet1.xml extracted/xl/sharedStrings.xml
```

The lexer, parser, and code that organizes cells into rows and columns are in `Parser/sources`. This is a work in progress focused on reading cell values.

Use fictional data for shared examples. Keep real schedules and their extracted XML in a local folder outside the repository.
