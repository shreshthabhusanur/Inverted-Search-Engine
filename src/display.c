
#include "inverted.h"

void display_database(hash_t *arr, int size)
{
    if (arr == NULL || size <= 0)
        return;

    int is_empty = 1;

    printf("\n");
    printf("=============== INVERTED DATABASE ===============\n");

    printf("%-8s %-20s %-12s %-25s %-12s\n",
           "INDEX", "WORD", "FILE COUNT",
           "FILE NAME", "WORD COUNT");

    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < size; i++)
    {
        main_t *m_temp = arr[i].main_node_link;

        while (m_temp != NULL)
        {
            is_empty = 0;

            sub_t *s_temp = m_temp->sub_link;
            int first_sub = 1;

            while (s_temp != NULL)
            {
                if (first_sub)
                {
                    printf("%-8d %-20s %-12d %-25s %-12d\n",
                           i,
                           m_temp->word,
                           m_temp->file_count,
                           s_temp->file_name,
                           s_temp->word_count);

                    first_sub = 0;
                }
                else
                {
                    printf("%-8s %-20s %-12s %-25s %-12d\n",
                           "", "", "",
                           s_temp->file_name,
                           s_temp->word_count);
                }

                s_temp = s_temp->next_sub_link;
            }

            m_temp = m_temp->main_link;
        }
    }

    if (is_empty)
    {
        printf("INFO: Database is empty.\n");
    }

    printf("==================================================\n");
}
