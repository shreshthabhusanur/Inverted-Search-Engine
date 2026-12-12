
#include "inverted.h"

int insert_word_to_hash(hash_t *arr,
                        char *word, char *filename)
{
    if (arr == NULL || word == NULL || filename == NULL)
        return FAILURE;

    if (strlen(word) >= WORD_SIZE ||
        strlen(filename) >= FILE_NAME_SIZE)
        return FAILURE;

    int index = get_hash_index(word[0]);

    main_t *m_temp = arr[index].main_node_link;
    main_t *m_prev = NULL;

    // Search for an existing word
    while (m_temp != NULL)
    {
        if (strcmp(m_temp->word, word) == 0)
        {
            sub_t *s_temp = m_temp->sub_link;
            sub_t *s_prev = NULL;

            // Check whether word exists in the same file
            while (s_temp != NULL)
            {
                if (strcmp(s_temp->file_name,
                           filename) == 0)
                {
                    if (s_temp->word_count == INT_MAX)
                        return FAILURE;

                    s_temp->word_count++;
                    return SUCCESS;
                }

                s_prev = s_temp;
                s_temp = s_temp->next_sub_link;
            }

            // Word exists, but in a new file
            sub_t *new_sub = malloc(sizeof(sub_t));

            if (new_sub == NULL)
                return FAILURE;

            new_sub->word_count = 1;
            strcpy(new_sub->file_name, filename);
            new_sub->next_sub_link = NULL;

            if (s_prev == NULL)
            {
                free(new_sub);
                return FAILURE;
            }

            s_prev->next_sub_link = new_sub;
            m_temp->file_count++;

            return SUCCESS;
        }

        m_prev = m_temp;
        m_temp = m_temp->main_link;
    }

    // Create a new main node and sub node
    main_t *new_main = malloc(sizeof(main_t));

    if (new_main == NULL)
        return FAILURE;

    sub_t *new_sub = malloc(sizeof(sub_t));

    if (new_sub == NULL)
    {
        free(new_main);
        return FAILURE;
    }

    strcpy(new_main->word, word);
    new_main->file_count = 1;
    new_main->sub_link = new_sub;
    new_main->main_link = NULL;

    new_sub->word_count = 1;
    strcpy(new_sub->file_name, filename);
    new_sub->next_sub_link = NULL;

    // Insert into hash bucket
    if (m_prev == NULL)
    {
        arr[index].main_node_link = new_main;
    }
    else
    {
        m_prev->main_link = new_main;
    }

    return SUCCESS;
}

int create_database(Flist *head, hash_t *arr)
{
    if (head == NULL || arr == NULL)
        return FAILURE;

    Flist *temp = head;
    int processed_files = 0;

    while (temp != NULL)
    {
        FILE *fp = fopen(temp->file_name, "r");

        if (fp == NULL)
        {
            printf("ERROR: Cannot open %s\n",
                   temp->file_name);
            return FAILURE;
        }

        char word[WORD_SIZE];
        int file_error = 0;

        while (fscanf(fp, "%255s", word) == 1)
        {
            if (normalize_word(word) == FAILURE)
                continue;

            if (insert_word_to_hash(arr, word,
                                    temp->file_name) == FAILURE)
            {
                printf("ERROR: Insertion failed for %s\n",
                       word);

                file_error = 1;
                break;
            }
        }

        if (ferror(fp))
        {
            printf("ERROR: Reading failed for %s\n",
                   temp->file_name);
            file_error = 1;
        }

        fclose(fp);

        if (file_error)
            return FAILURE;

        processed_files++;
        temp = temp->next;
    }

    return (processed_files > 0) ? SUCCESS : FAILURE;
}
