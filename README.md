# SWYNEX Persist Inventory Records (Inventory Billing CLI - Task 2)

## Overview
A C command-line persistence module that reads typed inventory records (`item_id`, `name`, `quantity`, `unit_price`, `stock`) using **bounded buffers**, saves them to disk using **checked binary and CSV file I/O**, reloads the binary store, and verifies byte-for-byte integrity alongside exact integer-cent totals.

> **Note:** All input datasets (`practice-data.csv`) are synthetic practice data provided by SWYNEX Technologies.

## Tools & Setup
- **Language:** C (C90/C99 compatible)
- **Compiler / IDE:** GCC / Dev-C++ on Windows
- **Build & Run:**
  ```bash
  gcc persist.c -o persist_cli
  ./persist_cli practice-data.csv
