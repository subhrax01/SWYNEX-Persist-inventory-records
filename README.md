# SWYNEX — Inventory Record Persistence (C)

A command-line inventory persistence program built in **C** for **SWYNEX Technologies Internship — Task 2**. The project demonstrates how structured inventory records can be loaded from a CSV file, stored in a binary file, reloaded, and checked for data integrity.

## Project overview

The program works with inventory records containing an item ID, name, quantity, unit price, and available stock. It uses a bounded array to keep the number of records within a fixed limit and checks important file operations for errors.

## Features

- Reads inventory records from a CSV input file.
- Uses a bounded array with a maximum capacity of **100 records**.
- Checks required CSV fields and skips rows with missing or negative values.
- Saves records to a binary file using checked `fwrite()` operations.
- Reloads saved records using checked `fread()` operations.
- Exports a readable CSV copy for inspection.
- Calculates inventory totals using integer cents.
- Compares the original and reloaded records byte-for-byte.

## Workflow

```text
practice-data.csv
       |
       v
 Load and validate records
       |
       v
 Save records to inventory_store.dat
       |
       +----> Export inventory_saved.csv
       |
       v
 Reload binary records
       |
       v
 Compare record count and stored data
       |
       v
 Display PASS / FAIL result
```

## Tech stack

| Component | Details |
| --- | --- |
| Language | C |
| Compiler | GCC |
| IDE | Dev-C++ or any C-compatible editor |
| Concepts | Structures, arrays, functions, pointers, file handling, validation |
| File formats | CSV and binary |

## Project files

| File | Purpose |
| --- | --- |
| `presist.c` | Main C source code for loading, saving, reloading, and verifying records |
| `practice-data.csv` | Synthetic sample inventory data used as input |
| `inventory_saved.csv` | Readable CSV export generated when the program runs |
| `inventory_store.dat` | Binary data file generated when the program runs |
| `Screenshot 2026-12-28 190729.png` | Project execution screenshot |

## Build and run

Make sure GCC is installed and available in your terminal.

1. Clone the repository:

   ```bash
   git clone https://github.com/subhrax01/SWYNEX-Persist-inventory-records.git
   cd SWYNEX-Persist-inventory-records
   ```

2. Compile the source file (the repository file is named `presist.c`):

   ```bash
   gcc presist.c -o presist
   ```

3. Run with the included sample data:

   **Windows (Command Prompt):**
   ```bash
   presist.exe practice-data.csv
   ```

   **Linux / macOS:**
   ```bash
   ./presist practice-data.csv
   ```

   The program also uses `practice-data.csv` by default when no filename argument is supplied.

## Data format

The input CSV uses this column order:

```csv
item_id,name,quantity,unit_price,stock
```

- `item_id`: unique sample item identifier
- `name`: item name
- `quantity`: quantity used for the inventory total
- `unit_price`: unit price stored as integer cents
- `stock`: available stock count

The included dataset contains synthetic practice records. It is not real business inventory.

## Integrity verification

After saving and reloading, the program checks:

1. Whether the number of records is unchanged.
2. Whether the original and reloaded record bytes match using `memcmp()`.
3. Whether the calculated totals agree.

A successful exact comparison is reported as **PASS (EXACT MATCH)**. The program returns a non-zero exit status if loading, persistence, or verification fails.

## Scope and limitations

- This is an educational command-line prototype, not a production inventory management system.
- The program supports up to 100 records per run.
- The binary file stores the C structure representation, so it is intended for use with a compatible build and environment.
- It does not include a database, graphical interface, authentication, or multi-user access.
- The sample CSV data is provided for practice and demonstration.

## Author

**Subhranil Paul**  
B.Sc. Computer Science (Honours) Student  
SWYNEX Technologies — Internship Project

---

*Built to practise C structures, bounded input handling, file I/O, data persistence, and integrity verification.*
