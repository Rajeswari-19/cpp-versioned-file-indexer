# Memory-Efficient Versioned File Indexer

A C++ application developed as part of **CS253** at **Indian Institute of Technology Kanpur (IIT Kanpur)**.

This project processes large text files using a fixed-size buffer to build a memory-efficient word-level index. It supports multiple analytical queries while ensuring memory usage remains independent of file size.

---

## Features

- Buffered file reading
- Case-insensitive tokenization
- Version-based indexing
- Word frequency queries
- Difference queries between versions
- Top-K frequent word analysis
- Command-line interface

---

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- Templates
- Polymorphism
- Exception Handling
- STL
- File Processing

---

## Concepts Demonstrated

- Buffered file processing
- Memory-efficient algorithms
- Version management
- Object-oriented design
- Runtime polymorphism
- Function overloading
- Templates
- Exception handling

---

## Repository Structure

```
.
├── analyzer.cpp
├── README.md
└── execution.png
```

---

## Compilation

```bash
g++ analyzer.cpp -o analyzer
```

---

## Example Usage

### Word Frequency Query

```bash
./analyzer --file test_logs.txt --version v1 --buffer 512 --query word --word error
```

### Top-K Query

```bash
./analyzer --file test_logs.txt --version v1 --buffer 512 --query top --top 10
```

### Difference Query

```bash
./analyzer --file1 dataset_v1.txt --version1 v1 \
           --file2 dataset_v2.txt --version2 v2 \
           --buffer 512 --query diff --word error
```

---

## Learning Outcomes

This project helped me gain practical experience with:

- Large file processing
- Memory-efficient programming
- C++ object-oriented design
- Command-line application development
- Standard Template Library (STL)

---

## Course Information

**Course:** CS253

**Institution:** Indian Institute of Technology Kanpur

---

## Author

**Rajeswari K**