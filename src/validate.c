
#include "inverted.h"

void create_hashtable(hash_t *arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        arr[i].index = i;
        arr[i].main_node_link = NULL;
    }
}

int get_hash_index(char ch)
{
    if (isalpha((unsigned char)ch))
    {
        return tolower((unsigned char)ch) - 'a';
    }

    return 26;
}

// Convert words to lowercase and remove non-alphanumeric characters
int normalize_word(char *word)
{
    int i, j = 0;

    if (word == NULL)
        return FAILURE;

    for (i = 0; word[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)word[i];

        if (isalnum(ch))
        {
            word[j++] = (char)tolower(ch);
        }
    }

    word[j] = '\0';

    return (j > 0) ? SUCCESS : FAILURE;
}

int insert_file_list(char *filename,
                     Flist **head, Flist **tail)
{
    if (filename == NULL ||
        strlen(filename) >= FILE_NAME_SIZE)
    {
        return FAILURE;
    }

    Flist *temp = *head;

    while (temp != NULL)
    {
        if (strcmp(temp->file_name, filename) == 0)
            return DUPLICATE_FILE;

        temp = temp->next;
    }

    Flist *new_node = malloc(sizeof(Flist));

    if (new_node == NULL)
        return FAILURE;

    strcpy(new_node->file_name, filename);

    new_node->prev = NULL;
    new_node->next = NULL;

    if (*head == NULL)
    {
        *head = new_node;
        *tail = new_node;
    }
    else
    {
        (*tail)->next = new_node;
        new_node->prev = *tail;
        *tail = new_node;
    }

    return SUCCESS;
}

int validate_arguments(int argc, char *argv[],
                       Flist **head, Flist **tail)
{
    int valid_count = 0;

    for (int i = 1; i < argc; i++)
    {
        char *ext = strrchr(argv[i], '.');

        if (ext == NULL || strcmp(ext, ".txt") != 0)
        {
            printf("WARNING: %s is not a .txt file.\n",
                   argv[i]);
            continue;
        }

        if (strlen(argv[i]) >= FILE_NAME_SIZE)
        {
            printf("WARNING: Filename too long: %s\n",
                   argv[i]);
            continue;
        }

        // Backup format uses semicolon separators.
        if (strchr(argv[i], ';') != NULL ||
            strchr(argv[i], '#') != NULL)
        {
            printf("WARNING: Unsupported filename: %s\n",
                   argv[i]);
            continue;
        }

        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL)
        {
            printf("WARNING: Cannot open %s\n", argv[i]);
            continue;
        }

        int ch = fgetc(fp);

        if (ch == EOF)
        {
            printf("WARNING: File %s is empty.\n",
                   argv[i]);
            fclose(fp);
            continue;
        }

        fclose(fp);

        int result = insert_file_list(argv[i],
                                      head, tail);

        if (result == DUPLICATE_FILE)
        {
            printf("WARNING: Duplicate file ignored: %s\n",
                   argv[i]);
        }
        else if (result == SUCCESS)
        {
            printf("INFO: Validated %s\n", argv[i]);
            valid_count++;
        }
        else
        {
            printf("ERROR: Could not add %s\n", argv[i]);
        }
    }

    return (valid_count > 0) ? SUCCESS : FAILURE;
}

void free_file_list(Flist **head, Flist **tail)
{
    Flist *temp = *head;

    while (temp != NULL)
    {
        Flist *next = temp->next;
        free(temp);
        temp = next;
    }

    *head = NULL;
    *tail = NULL;
}
