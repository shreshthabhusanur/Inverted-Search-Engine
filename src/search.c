
#include "inverted.h"

int search_database(hash_t *arr, char *word)
{
    if (arr == NULL || word == NULL)
        return FAILURE;

    char search_word[WORD_SIZE];

    if (strlen(word) >= WORD_SIZE)
    {
        printf("ERROR: Search word is too long.\n");
        return FAILURE;
    }

    strcpy(search_word, word);

    if (normalize_word(search_word) == FAILURE)
    {
        printf("ERROR: Invalid search word.\n");
        return FAILURE;
    }

    int index = get_hash_index(search_word[0]);

    main_t *m_temp = arr[index].main_node_link;

    while (m_temp != NULL)
    {
        if (strcmp(m_temp->word, search_word) == 0)
        {
            printf("\nWord '%s' found!\n",
                   search_word);

            printf("Present in %d file(s):\n",
                   m_temp->file_count);

            sub_t *s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                printf(" -> File: %-25s | Occurrences: %d\n",
                       s_temp->file_name,
                       s_temp->word_count);

                s_temp = s_temp->next_sub_link;
            }

            return SUCCESS;
        }

        m_temp = m_temp->main_link;
    }

    printf("\nWord '%s' not found in database.\n",
           search_word);

    return DATA_NOT_FOUND;
}
