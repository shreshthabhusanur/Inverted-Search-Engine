
#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

#define SUCCESS          0
#define FAILURE         -1
#define DATA_NOT_FOUND  -2
#define FILE_EMPTY      -3
#define FILE_NOT_PRESENT -4
#define DUPLICATE_FILE  -5

#define HASH_SIZE 27
#define WORD_SIZE 256
#define FILE_NAME_SIZE 256
#define INPUT_SIZE 512

// Doubly Linked List for input files
typedef struct node
{
    char file_name[FILE_NAME_SIZE];
    struct node *prev;
    struct node *next;
} Flist;

// Sub-node: filename and word occurrence count
typedef struct sub_node
{
    int word_count;
    char file_name[FILE_NAME_SIZE];
    struct sub_node *next_sub_link;
} sub_t;

// Main-node: unique word and number of files
typedef struct main_node
{
    char word[WORD_SIZE];
    int file_count;
    sub_t *sub_link;
    struct main_node *main_link;
} main_t;

// Hash table
typedef struct hash_table
{
    int index;
    main_t *main_node_link;
} hash_t;

// Hash table functions
void create_hashtable(hash_t *arr, int size);
int get_hash_index(char ch);

// File validation functions
int validate_arguments(int argc, char *argv[],
                       Flist **head, Flist **tail);

int insert_file_list(char *filename,
                     Flist **head, Flist **tail);

// Database creation
int create_database(Flist *head, hash_t *arr);

int insert_word_to_hash(hash_t *arr,
                        char *word, char *filename);

// Display and search
void display_database(hash_t *arr, int size);

int search_database(hash_t *arr, char *word);

// Save and update
int save_database(hash_t *arr, int size,
                  char *backup_file);

int update_database(hash_t *arr,
                    Flist **head,
                    Flist **tail,
                    char *backup_file);

// Utility functions
int normalize_word(char *word);

void free_database(hash_t *arr, int size);

void free_file_list(Flist **head, Flist **tail);

int is_valid_backup_filename(char *filename);

#endif
