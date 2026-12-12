
#include "inverted.h"

int is_valid_backup_filename(char *filename)
{
    if (filename == NULL || filename[0] == '\0')
        return FAILURE;

    if (strlen(filename) >= FILE_NAME_SIZE)
        return FAILURE;

    char *ext = strrchr(filename, '.');

    if (ext == NULL || strcmp(ext, ".txt") != 0)
        return FAILURE;

    if (strchr(filename, ';') != NULL ||
        strchr(filename, '#') != NULL)
        return FAILURE;

    return SUCCESS;
}

int save_database(hash_t *arr, int size,
                  char *backup_file)
{
    if (arr == NULL || size != HASH_SIZE ||
        is_valid_backup_filename(backup_file) == FAILURE)
    {
        printf("ERROR: Invalid backup filename or database.\n");
        return FAILURE;
    }

    FILE *fp = fopen(backup_file, "w");

    if (fp == NULL)
    {
        perror("fopen");
        return FAILURE;
    }

    int write_error = 0;

    for (int i = 0; i < size && !write_error; i++)
    {
        main_t *m_temp = arr[i].main_node_link;

        while (m_temp != NULL)
        {
            if (fprintf(fp, "#%d;%s;%d;",
                        i,
                        m_temp->word,
                        m_temp->file_count) < 0)
            {
                write_error = 1;
                break;
            }

            sub_t *s_temp = m_temp->sub_link;

            int actual_file_count = 0;

            while (s_temp != NULL)
            {
                if (fprintf(fp, "%s;%d;",
                            s_temp->file_name,
                            s_temp->word_count) < 0)
                {
                    write_error = 1;
                    break;
                }

                actual_file_count++;
                s_temp = s_temp->next_sub_link;
            }

            if (write_error)
                break;

            if (actual_file_count != m_temp->file_count)
            {
                write_error = 1;
                break;
            }

            if (fprintf(fp, "#\n") < 0)
            {
                write_error = 1;
                break;
            }

            m_temp = m_temp->main_link;
        }
    }

    if (fclose(fp) != 0)
        write_error = 1;

    if (write_error)
    {
        printf("ERROR: Database backup was incomplete.\n");
        return FAILURE;
    }

    return SUCCESS;
}
