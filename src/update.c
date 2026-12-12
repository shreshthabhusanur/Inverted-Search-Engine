
#define _POSIX_C_SOURCE 200809L

#include "inverted.h"

// Strict integer conversion
static int parse_integer(const char *str, int *value)
{
    char *end;

    if (str == NULL || *str == '\0')
        return FAILURE;

    errno = 0;
    long num = strtol(str, &end, 10);

    if (errno != 0 || *end != '\0' ||
        num < 0 || num > INT_MAX)
    {
        return FAILURE;
    }

    *value = (int)num;
    return SUCCESS;
}

// Check if a word already exists
static int word_exists(hash_t *arr, int index, char *word)
{
    main_t *temp = arr[index].main_node_link;

    while (temp != NULL)
    {
        if (strcmp(temp->word, word) == 0)
            return 1;

        temp = temp->main_link;
    }

    return 0;
}

// Free temporary main node and its sub-nodes
static void free_main_node(main_t *node)
{
    if (node == NULL)
        return;

    sub_t *temp = node->sub_link;

    while (temp != NULL)
    {
        sub_t *next = temp->next_sub_link;
        free(temp);
        temp = next;
    }

    free(node);
}

// Remove a restored file from the pending list
static void remove_file_from_list(Flist **head,
                                  Flist **tail,
                                  char *filename)
{
    Flist *temp = *head;

    while (temp != NULL)
    {
        if (strcmp(temp->file_name, filename) == 0)
        {
            if (temp->prev != NULL)
                temp->prev->next = temp->next;
            else
                *head = temp->next;

            if (temp->next != NULL)
                temp->next->prev = temp->prev;
            else
                *tail = temp->prev;

            free(temp);
            return;
        }

        temp = temp->next;
    }
}

int update_database(hash_t *arr,
                    Flist **head,
                    Flist **tail,
                    char *backup_file)
{
    if (arr == NULL || head == NULL || tail == NULL ||
        is_valid_backup_filename(backup_file) == FAILURE)
    {
        return FAILURE;
    }

    FILE *fp = fopen(backup_file, "r");

    if (fp == NULL)
    {
        printf("ERROR: Cannot open backup file %s\n",
               backup_file);
        return FILE_NOT_PRESENT;
    }

    // Restore into a temporary hash table
    hash_t temp_arr[HASH_SIZE];
    create_hashtable(temp_arr, HASH_SIZE);

    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;

    int valid_entries = 0;
    int failed = 0;

    while ((length = getline(&line, &capacity, fp)) != -1)
    {
        // Remove newline characters
        while (length > 0 &&
               (line[length - 1] == '\n' ||
                line[length - 1] == '\r'))
        {
            line[--length] = '\0';
        }

        if (length < 2 || line[0] != '#' ||
            line[length - 1] != '#')
        {
            failed = 1;
            break;
        }

        // Remove boundary markers
        line[length - 1] = '\0';

        char *saveptr = NULL;
        char *token = strtok_r(line + 1, ";", &saveptr);

        int index, file_count;

        if (parse_integer(token, &index) == FAILURE ||
            index >= HASH_SIZE)
        {
            failed = 1;
            break;
        }

        token = strtok_r(NULL, ";", &saveptr);

        if (token == NULL ||
            strlen(token) >= WORD_SIZE)
        {
            failed = 1;
            break;
        }

        char word[WORD_SIZE];
        strcpy(word, token);

        // Backup words must already be normalized
        char normalized[WORD_SIZE];
        strcpy(normalized, word);

        if (normalize_word(normalized) == FAILURE ||
            strcmp(normalized, word) != 0 ||
            get_hash_index(word[0]) != index)
        {
            failed = 1;
            break;
        }

        token = strtok_r(NULL, ";", &saveptr);

        if (parse_integer(token, &file_count) == FAILURE ||
            file_count <= 0)
        {
            failed = 1;
            break;
        }

        if (word_exists(temp_arr, index, word))
        {
            failed = 1;
            break;
        }

        main_t *new_main = malloc(sizeof(main_t));

        if (new_main == NULL)
        {
            failed = 1;
            break;
        }

        strcpy(new_main->word, word);
        new_main->file_count = file_count;
        new_main->sub_link = NULL;
        new_main->main_link = NULL;

        sub_t *s_tail = NULL;
        int sub_count = 0;

        for (int i = 0; i < file_count; i++)
        {
            char *fname = strtok_r(NULL, ";", &saveptr);

            char *wcount_str = strtok_r(NULL, ";", &saveptr);

            int wcount;

            if (fname == NULL ||
                wcount_str == NULL ||
                strlen(fname) >= FILE_NAME_SIZE ||
                strchr(fname, '#') != NULL ||
                strchr(fname, ';') != NULL ||
                parse_integer(wcount_str, &wcount) == FAILURE ||
                wcount <= 0)
            {
                failed = 1;
                break;
            }

            // Reject duplicate filenames within one word
            for (sub_t *check = new_main->sub_link;
                 check != NULL;
                 check = check->next_sub_link)
            {
                if (strcmp(check->file_name, fname) == 0)
                    failed = 1;
            }

            if (failed)
                break;

            sub_t *new_sub = malloc(sizeof(sub_t));

            if (new_sub == NULL)
            {
                failed = 1;
                break;
            }

            strcpy(new_sub->file_name, fname);
            new_sub->word_count = wcount;
            new_sub->next_sub_link = NULL;

            if (new_main->sub_link == NULL)
                new_main->sub_link = new_sub;
            else
                s_tail->next_sub_link = new_sub;

            s_tail = new_sub;
            sub_count++;
        }

        if (failed || sub_count != file_count)
        {
            free_main_node(new_main);
            failed = 1;
            break;
        }

        // No extra tokens are permitted
        if (strtok_r(NULL, ";", &saveptr) != NULL)
        {
            free_main_node(new_main);
            failed = 1;
            break;
        }

        // Insert into temporary database
        main_t *m_temp = temp_arr[index].main_node_link;

        if (m_temp == NULL)
        {
            temp_arr[index].main_node_link = new_main;
        }
        else
        {
            while (m_temp->main_link != NULL)
                m_temp = m_temp->main_link;

            m_temp->main_link = new_main;
        }

        valid_entries++;
    }

    if (ferror(fp))
        failed = 1;

    free(line);
    fclose(fp);

    if (failed || valid_entries == 0)
    {
        free_database(temp_arr, HASH_SIZE);
        printf("ERROR: Invalid or incomplete backup database.\n");
        return FAILURE;
    }

    // Transfer the validated database
    for (int i = 0; i < HASH_SIZE; i++)
    {
        if (temp_arr[i].main_node_link != NULL)
        {
            if (arr[i].main_node_link != NULL)
            {
                free_database(temp_arr, HASH_SIZE);
                return FAILURE;
            }

            arr[i].main_node_link = temp_arr[i].main_node_link;
            temp_arr[i].main_node_link = NULL;
        }
    }

    // Remove restored filenames from pending list
    for (int i = 0; i < HASH_SIZE; i++)
    {
        main_t *m_temp = arr[i].main_node_link;

        while (m_temp != NULL)
        {
            sub_t *s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                remove_file_from_list(head, tail,
                                      s_temp->file_name);

                s_temp = s_temp->next_sub_link;
            }

            m_temp = m_temp->main_link;
        }
    }

    free_database(temp_arr, HASH_SIZE);

    printf("INFO: Database restored successfully.\n");

    return SUCCESS;
}

// Release all database memory
void free_database(hash_t *arr, int size)
{
    if (arr == NULL)
        return;

    for (int i = 0; i < size; i++)
    {
        main_t *m_temp = arr[i].main_node_link;

        while (m_temp != NULL)
        {
            main_t *next_main = m_temp->main_link;

            sub_t *s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                sub_t *next_sub = s_temp->next_sub_link;
                free(s_temp);
                s_temp = next_sub;
            }

            free(m_temp);
            m_temp = next_main;
        }

        arr[i].main_node_link = NULL;
    }
}
