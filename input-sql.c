#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>
#include "input.h"

DataElement *read_sql_database(const char *database, const char *table, const char *valname, const char *labname, int *size) {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    DataElement *data = malloc(1024 * sizeof(DataElement)); // Initial capacity
    int capacity = 1024;

    *size = 0;

    // Open the SQLite database
    if (sqlite3_open(database, &db) != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        exit(EXIT_FAILURE);
    }

    // Build the SQL query
    char query[1024];
    if (labname) {
        snprintf(query, sizeof(query), "SELECT %s, %s FROM %s;", valname, labname, table);
    } else {
        snprintf(query, sizeof(query), "SELECT %s FROM %s;", valname, table);
    }

    // Prepare the SQL statement
    if (sqlite3_prepare_v2(db, query, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }

    // Execute the query and fetch rows
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (*size == capacity) {
            capacity *= 2;
            data = realloc(data, capacity * sizeof(DataElement));
        }

        data[*size].value = sqlite3_column_double(stmt, 0);
        if (labname) {
            const unsigned char *label = sqlite3_column_text(stmt, 1);
            data[*size].label = label ? strdup((const char *)label) : NULL;
        } else {
            data[*size].label = NULL;
        }
        (*size)++;
    }

    // Finalize the statement and close the database
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return data;
}
