#ifndef INPUT_H
#define INPUT_H

/**
 * @file input.h
 * @brief Header file for input handling.
 */

typedef struct {
    double value;     /**< The numerical value of the data element. */
    char *label;      /**< The label of the data element. Can be NULL. */
} DataElement;

/**
 * @brief Reads data from a plain text file.
 * 
 * @param filename The name of the file to read.
 * @param size Pointer to an integer where the size of the array will be stored.
 * @return A dynamically allocated array of DataElement structures.
 */
DataElement *read_plain_file(const char *filename, int *size);

#endif // INPUT_H

/**
 * @brief Reads data from a text file with specified separators and columns.
 * @param filename The name of the text file to read.
 * @param colsep The column separator character.
 * @param valcol The column index for values (1-based).
 * @param labcol The column index for labels (1-based), or 0 if none.
 * @param size Pointer to store the size of the resulting data array.
 * @return Pointer to the array of DataElement structures.
 */
DataElement *read_text_file(const char *filename, const char *colsep, int valcol, int labcol, int *size);

/**
 * @brief Reads data from an SQLite database.
 * @param database The path to the SQLite database file.
 * @param table The name of the table to query.
 * @param valname The name of the column containing values.
 * @param labname The name of the column containing labels (optional).
 * @param size Pointer to store the size of the resulting data array.
 * @return Pointer to the array of DataElement structures.
 */
DataElement *read_sql_database(const char *database, const char *table, const char *valname, const char *labname, int *size);


