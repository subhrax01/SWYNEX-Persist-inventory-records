#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS   100
#define MAX_LINE    256
#define MAX_ID      32
#define MAX_NAME    64

#define CSV_INPUT   "practice-data.csv"
#define BIN_STORE   "inventory_store.dat"
#define CSV_OUTPUT  "inventory_saved.csv"

typedef struct {
    char item_id[MAX_ID];
    char name[MAX_NAME];
    int quantity;
    int unit_price_cents;
    int stock;
} Item;

/* Safe bounded string copy */
static void safe_copy(char *dest, size_t dest_size, const char *src) {
    if (dest_size == 0) return;
    strncpy(dest, src, dest_size - 1);
    dest[dest_size - 1] = '\0';
}

/* Format cents as $X.XX */
static void format_dollars(long long cents, char *buf, size_t buf_size) {
    long long abs_cents = (cents < 0) ? -cents : cents;
    if (cents < 0) {
        snprintf(buf, buf_size, "-$%lld.%02lld", abs_cents / 100, abs_cents % 100);
    } else {
        snprintf(buf, buf_size, "$%lld.%02lld", abs_cents / 100, abs_cents % 100);
    }
}

/* Step 1: Load records from CSV into bounded array */
int load_from_csv(const char *filename, Item items[], int max_items) {
    FILE *fp = fopen(filename, "r");
    char line[MAX_LINE];
    int count = 0;

    if (!fp) {
        printf("[ERROR] Cannot open input file: %s\n", filename);
        return -1;
    }

    /* Skip header row */
    if (!fgets(line, sizeof(line), fp)) {
        printf("[VALIDATION] Input file '%s' is empty.\n", filename);
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        char *tok_id, *tok_name, *tok_qty, *tok_price, *tok_stock;
        Item *it;

        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        if (count >= max_items) {
            printf("[WARN] Bounded buffer limit (%d) reached; remaining rows ignored.\n", max_items);
            break;
        }

        tok_id    = strtok(line, ",");
        tok_name  = strtok(NULL, ",");
        tok_qty   = strtok(NULL, ",");
        tok_price = strtok(NULL, ",");
        tok_stock = strtok(NULL, ",");

        if (!tok_id || !tok_name || !tok_qty || !tok_price || !tok_stock) {
            printf("[WARN] Skipping row with missing field(s).\n");
            continue;
        }

        it = &items[count];
        memset(it, 0, sizeof(Item));
        safe_copy(it->item_id, sizeof(it->item_id), tok_id);
        safe_copy(it->name, sizeof(it->name), tok_name);
        it->quantity = atoi(tok_qty);
        it->unit_price_cents = atoi(tok_price);
        it->stock = atoi(tok_stock);

        if (it->quantity < 0 || it->unit_price_cents < 0 || it->stock < 0) {
            printf("[WARN] Invalid negative value in %s; skipping.\n", it->item_id);
            continue;
        }
        count++;
    }

    if (fclose(fp) != 0) {
        printf("[WARN] Failed to close file cleanly: %s\n", filename);
    }
    return count;
}

/* Step 2: Save records to binary store with checked I/O */
int save_to_binary(const char *filename, const Item items[], int count) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("[ERROR] Cannot open binary file for writing: %s\n", filename);
        return -1;
    }

    if (fwrite(&count, sizeof(int), 1, fp) != 1) {
        printf("[ERROR] Failed to write record count to %s\n", filename);
        fclose(fp);
        return -1;
    }

    if (count > 0 && fwrite(items, sizeof(Item), (size_t)count, fp) != (size_t)count) {
        printf("[ERROR] Failed to write item records to %s\n", filename);
        fclose(fp);
        return -1;
    }

    if (fclose(fp) != 0) {
        printf("[ERROR] Failed to flush/close binary file: %s\n", filename);
        return -1;
    }
    return 0;
}

/* Step 3: Reload records from binary store with checked I/O */
int reload_from_binary(const char *filename, Item items[], int max_items) {
    FILE *fp = fopen(filename, "rb");
    int count = 0;

    if (!fp) {
        printf("[ERROR] Cannot open binary file for reading: %s\n", filename);
        return -1;
    }

    if (fread(&count, sizeof(int), 1, fp) != 1) {
        printf("[ERROR] Failed to read record count from %s (corrupt or empty file)\n", filename);
        fclose(fp);
        return -1;
    }

    if (count < 0 || count > max_items) {
        printf("[ERROR] Invalid record count (%d) exceeds bounded buffer (%d)\n", count, max_items);
        fclose(fp);
        return -1;
    }

    if (count > 0 && fread(items, sizeof(Item), (size_t)count, fp) != (size_t)count) {
        printf("[ERROR] Incomplete read from %s\n", filename);
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return count;
}

/* Optional CSV export for human-readable verification */
int save_to_csv(const char *filename, const Item items[], int count) {
    FILE *fp = fopen(filename, "w");
    int i;

    if (!fp) {
        printf("[ERROR] Cannot open CSV output file: %s\n", filename);
        return -1;
    }

    fprintf(fp, "item_id,name,quantity,unit_price,stock\n");
    for (i = 0; i < count; i++) {
        fprintf(fp, "%s,%s,%d,%d,%d\n",
                items[i].item_id,
                items[i].name,
                items[i].quantity,
                items[i].unit_price_cents,
                items[i].stock);
    }

    if (fclose(fp) != 0) {
        printf("[ERROR] Error closing CSV output file: %s\n", filename);
        return -1;
    }
    return 0;
}

long long calculate_total_cents(const Item items[], int count) {
    long long total = 0;
    int i;
    for (i = 0; i < count; i++) {
        total += (long long)items[i].quantity * (long long)items[i].unit_price_cents;
    }
    return total;
}

int main(int argc, char *argv[]) {
    const char *input_file = (argc > 1) ? argv[1] : CSV_INPUT;
    Item original[MAX_ITEMS];
    Item reloaded[MAX_ITEMS];
    int loaded_count, reloaded_count, exact_match;
    long long orig_total, reload_total;
    char orig_buf[32], reload_buf[32];

    printf("=== Inventory Persistence CLI (Task 2) ===\n");
    printf("Input file: %s | Buffer limit: %d items\n\n", input_file, MAX_ITEMS);

    /* 1. Load from CSV */
    loaded_count = load_from_csv(input_file, original, MAX_ITEMS);
    if (loaded_count < 0) {
        printf("[RESULT] Stopped safely due to missing/unreadable input.\n");
        return 1;
    }
    if (loaded_count == 0) {
        printf("[RESULT] 0 valid records loaded. Nothing to persist.\n");
        return 0;
    }
    printf("[STEP 1] Loaded %d records from '%s'.\n", loaded_count, input_file);

    /* 2. Save to Binary & CSV */
    if (save_to_binary(BIN_STORE, original, loaded_count) != 0) {
        return 1;
    }
    printf("[STEP 2] Saved %d records to '%s' (checked binary I/O).\n", loaded_count, BIN_STORE);

    if (save_to_csv(CSV_OUTPUT, original, loaded_count) == 0) {
        printf("[STEP 2b] Exported readable backup to '%s'.\n", CSV_OUTPUT);
    }

    /* 3. Reload from Binary & Verify */
    reloaded_count = reload_from_binary(BIN_STORE, reloaded, MAX_ITEMS);
    if (reloaded_count < 0) {
        return 1;
    }
    printf("[STEP 3] Reloaded %d records from '%s'.\n", reloaded_count, BIN_STORE);

    orig_total = calculate_total_cents(original, loaded_count);
    reload_total = calculate_total_cents(reloaded, reloaded_count);
    exact_match = (loaded_count == reloaded_count) &&
                  (memcmp(original, reloaded, (size_t)loaded_count * sizeof(Item)) == 0);

    format_dollars(orig_total, orig_buf, sizeof(orig_buf));
    format_dollars(reload_total, reload_buf, sizeof(reload_buf));

    printf("\n--- Persistence Verification ---\n");
    printf("Original count : %d | Total: %lld cents (%s)\n", loaded_count, orig_total, orig_buf);
    printf("Reloaded count : %d | Total: %lld cents (%s)\n", reloaded_count, reload_total, reload_buf);
    printf("Byte-for-byte match: %s\n", exact_match ? "PASS (EXACT MATCH)" : "FAIL");

    return exact_match ? 0 : 1;
}
