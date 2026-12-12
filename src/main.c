#include "inverted.h"
//Inverted Indexing is a Data Structures and Algorithms project implemented in C that maps unique 
//words from multiple text files to their locations for fast full-text search. 
//Instead of scanning every file sequentially, it organizes extracted words into a searchable 
//database using hash tables and linked lists. The program indexes file names along with word 
//occurrence counts, allowing quick keyword lookups as well as saving and updating the database.
// Read a valid integer from the user
static int read_choice(int *choice)
{
    char input[INPUT_SIZE];
    char *end;

    if (fgets(input, sizeof(input), stdin) == NULL)
        return FAILURE;

    errno = 0;
    long value = strtol(input, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    if (errno != 0 || end == input ||
        *end != '\0' ||
        value < INT_MIN || value > INT_MAX)
    {
        return FAILURE;
    }

    *choice = (int)value;
    return SUCCESS;
}

// Read a filename or search word

static int read_string(char *buffer, size_t size)
{
    if (fgets(buffer, size, stdin) == NULL)
        return FAILURE;

    size_t len = strlen(buffer);

    // Check whether the input contains a newline
    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
    }
    else if (!feof(stdin))
    {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        return FAILURE;
    }

    if (buffer[0] == '\0')
        return FAILURE;

    return SUCCESS;
}


// Check whether backup filename matches a pending input file
static int is_input_file(Flist *head, char *filename)
{
    while (head != NULL)
    {
        if (strcmp(head->file_name, filename) == 0)
            return 1;

        head = head->next;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("ERROR: Insufficient arguments.\n");
        printf("Usage: %s <file1.txt> <file2.txt> ...\n",
               argv[0]);

        return FAILURE;
    }

    hash_t arr[HASH_SIZE];

    create_hashtable(arr, HASH_SIZE);

    Flist *head = NULL;
    Flist *tail = NULL;

    if (validate_arguments(argc, argv,
                           &head, &tail) == FAILURE)
    {
        printf("ERROR: No valid input files available.\n");

        free_file_list(&head, &tail);

        return FAILURE;
    }

    int choice;
    int db_created = 0;
    int db_updated = 0;

    char word[WORD_SIZE];
    char backup_file[FILE_NAME_SIZE];

    while (1)
    {
        printf("\n========== INVERTED SEARCH MENU ==========\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("==========================================\n");

        printf("Enter your choice: ");

        if (read_choice(&choice) == FAILURE)
        {
            printf("ERROR: Enter a valid integer choice.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                if (db_created)
                {
                    printf("INFO: Database is already created.\n");
                    break;
                }

                if (head == NULL)
                {
                    printf("INFO: No pending files to index.\n");
                    break;
                }

                if (create_database(head, arr) == SUCCESS)
                {
                    db_created = 1;

                    printf("SUCCESS: Database created successfully.\n");
                }
                else
                {
                    printf("ERROR: Database creation failed.\n");
                    printf("Check the files and database before retrying.\n");
                }

                break;

            case 2:
                if (!db_created && !db_updated)
                {
                    printf("ERROR: Create or update the database first.\n");
                    break;
                }

                display_database(arr, HASH_SIZE);
                break;

            case 3:
                if (!db_created && !db_updated)
                {
                    printf("ERROR: Create or update the database first.\n");
                    break;
                }

                printf("Enter the word to search: ");

                if (read_string(word, sizeof(word)) == FAILURE)
                {
                    printf("ERROR: Invalid search input.\n");
                    break;
                }

                search_database(arr, word);
                break;

            case 4:
                if (!db_created && !db_updated)
                {
                    printf("ERROR: No database available to save.\n");
                    break;
                }

                printf("Enter backup filename: ");

                if (read_string(backup_file,
                                sizeof(backup_file)) == FAILURE)
                {
                    printf("ERROR: Invalid filename.\n");
                    break;
                }

                if (is_valid_backup_filename(backup_file) == FAILURE)
                {
                    printf("ERROR: Backup must be a valid .txt filename.\n");
                    break;
                }

                if (is_input_file(head, backup_file))
                {
                    printf("ERROR: Backup cannot overwrite an input file.\n");
                    break;
                }

                if (save_database(arr, HASH_SIZE,
                                  backup_file) == SUCCESS)
                {
                    printf("SUCCESS: Database saved to %s\n",
                           backup_file);
                }
                else
                {
                    printf("ERROR: Database saving failed.\n");
                }

                break;

            case 5:
                if (db_created || db_updated)
                {
                    printf("ERROR: Database has already been created or updated.\n");
                    break;
                }

                printf("Enter backup filename to load: ");

                if (read_string(backup_file,
                                sizeof(backup_file)) == FAILURE)
                {
                    printf("ERROR: Invalid filename.\n");
                    break;
                }

                if (is_valid_backup_filename(backup_file) == FAILURE)
                {
                    printf("ERROR: Invalid backup filename.\n");
                    break;
                }

                if (is_input_file(head, backup_file))
                {
                    printf("ERROR: Backup file cannot be an input file.\n");
                    break;
                }

                if (update_database(arr, &head, &tail,
                                    backup_file) == SUCCESS)
                {
                    db_updated = 1;

                    printf("SUCCESS: Database restored successfully.\n");
                }
                else
                {
                    printf("ERROR: Database restoration failed.\n");
                }

                break;

            case 6:
                printf("Exiting program.\n");

                free_database(arr, HASH_SIZE);
                free_file_list(&head, &tail);

                return SUCCESS;

            default:
                printf("ERROR: Invalid menu choice.\n");
        }
    }
}
