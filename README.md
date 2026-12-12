# Inverted Search Engine (Inverted Indexing in C)

A command-line text indexing and search utility written in C that builds an **Inverted Index** across multiple `.txt` files using **Hash Tables** and **Singly Linked Lists** for fast keyword retrieval.

## 📌 Overview

An **inverted index** maps unique words back to the documents in which they appear along with their occurrence frequencies—the core data structure behind modern search engines. This application validates input text files, hashes extracted words into a 27-bucket hash table (`a–z` plus non-alphabetic characters), tracks per-file word counts via nested linked lists, and supports saving and restoring index backups.

## ✨ Features

* **File Validation & Deduplication:** Verifies that input files exist, are non-empty, and removes duplicate filenames from the processing queue.
* **Fast Hash-Based Indexing:** Organizes unique words into a 27-slot hash table with chaining (`MainNode` for unique words and `SubNode` for file occurrences).
* **Instant Keyword Search:** Looks up any word in O(1) average bucket lookup time and displays every file containing the word along with its frequency count.
* **Structured Database Display:** Prints a tabular breakdown of all indexed words, hash indices, file counts, and per-file occurrence frequencies.
* **Database Backup & Restore (`Save` / `Update`):** Serializes the in-memory hash table to a backup file (`#index;word;file_count;file_name;word_count;#`) and reloads saved backups while preventing duplicate file indexing.

## 🛠️ Tech Stack & Concepts

* **Language:** C (C99/C11)
* **Compiler:** GCC
* **Core Concepts:** Hash Tables with Chaining, Multi-Level Singly Linked Lists, Dynamic Memory Allocation (`malloc`, `free`), String Tokenization (`strtok`, `fscanf`), File Serialization & Parsing, CLI Argument Validation.

## 📂 Project Structure

```text
├── src/
│   ├── main.c               # Interactive menu loop and database state management
│   ├── file_validation.c    # Validates CLI file arguments and builds unique file list
│   ├── create_db.c          # Tokenizes files and populates the hash table & linked lists
│   ├── display_db.c         # Prints formatted index contents to the terminal
│   ├── search_db.c          # Queries the hash table for a specific word
│   ├── save_db.c            # Exports the current hash table into a formatted backup file
│   ├── update_db.c          # Restores an index backup and filters out already-indexed files
│   └── inverted_search.h    # HashTable, MainNode, SubNode structs and function prototypes
└── samples/
    ├── file1.txt            # Sample text file 1 for testing
    └── file2.txt            # Sample text file 2 for testing
```

## 🚀 Getting Started

### Prerequisites

* GCC compiler installed on Linux, macOS, or Windows (MinGW/WSL).

### Compilation

Compile all `.c` source files into an executable:

```bash
gcc src/*.c -o inverted_search
```

## 💻 Usage

Pass one or more `.txt` files as command-line arguments when launching the program:

```bash
./inverted_search samples/file1.txt samples/file2.txt
```

### Interactive Menu

```text
Select your choice among following options:
1. Create Database
2. Display Database
3. Search Database
4. Save Database
5. Update Database
6. Exit
```

1. **Create Database:** Parses all validated input files and populates the inverted index hash table.
2. **Display Database:** Displays every indexed word, its hash bucket index, total file count, and individual file frequencies.
3. **Search Database:** Prompts for a search word and lists all matching files and occurrence counts.
4. **Save Database:** Prompts for a backup filename (e.g., `backup.txt`) and writes the serialized database to disk.
5. **Update Database:** Loads an existing backup file into memory (before database creation) and removes already-indexed files from the pending file list so you can index new files without duplicates.

## 🧠 How It Works

1. **Two-Tier Linked List Architecture:**
   * **Hash Table (Size 27):** Maps the first character of each word (`a-z` $\rightarrow$ `0-25`, symbols/numbers $\rightarrow$ `26`).
   * **`MainNode`:** Stores a unique word, `file_count` (number of files containing it), a pointer to its `SubNode` list, and a pointer to the next `MainNode` in the bucket.
   * **`SubNode`:** Stores `file_name`, `word_count` (frequency in that specific file), and a pointer to the next `SubNode`.
2. **Incremental Indexing:** When a word is read from a file, the engine hashes its initial character, searches the bucket for an existing `MainNode`, and either increments the matching `SubNode` frequency or appends a new node.
3. **Serialized Persistence:** `save_db` writes structured records delimited by `#` and `;`, allowing `update_db` to reconstruct the exact pointer hierarchy on future runs.
