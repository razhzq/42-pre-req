/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muabdul- <muabdul-@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/04 21:28:30 by muabdul-          #+#    #+#             */
/*   Updated: 2025/01/05 18:29:38 by muabdul-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

char *remove_used_data(char *data)
{
    int i;
    char *new_data;

    i = 0;
    if (!data || data[0] == '\0')
        return (NULL);
    while (data[i] != '\n' && data[i] != '\0')
        i++;
    if (data[i] == '\0')
        return (free(data), NULL);
    if (data[i] == '\n')
        i++;
   new_data = ft_substr(data, i, ft_strlen(data));
   free(data);
   return new_data;
}

char *extract_current_line(char *data)
{
    int len;
    char *line;

    len = 0;
    if (!data || data[0] == '\0')
        return (NULL);
    while (data[len] != '\n' && data[len] != '\0')
        ++len;
    if (data[len] == '\n')
        ++len;
    line = ft_substr(data, 0, len);
    return line;
}

char *handle_data_read(char *data, char *temp)
{
    char *new_data;
    if (data == NULL)
        new_data = ft_strjoin("", temp);
    else
    {
        new_data = ft_strjoin(data, temp);
        free(data);
    }
    return new_data;
}

char *read_text_data(int fd, char *data)
{
    int bytes;
    char *temp;

    temp = malloc(sizeof(char) * (BUFFER_SIZE + 1));
    if (!temp)
        return NULL;
    bytes = 1;
    while (bytes > 0)
    {
        bytes = read(fd, temp, BUFFER_SIZE);
        if (bytes == -1)
        { 
            free(temp);
            free(data);
            return NULL;
        }
        temp[bytes] = '\0';
        data = handle_data_read(data, temp);
        if (ft_strchr(data, '\n'))
            break;
    }
    free(temp);
    return data;
}

char *get_next_line(int fd)
{
    static char *data;
    char *line;

    if (BUFFER_SIZE <= 0 || fd < 0 || read(fd, NULL, 0) < 0)
        return NULL;
    data = read_text_data(fd, data);
    if (data == NULL || *data == '\0')
        return NULL;
    line = extract_current_line(data);
    data = remove_used_data(data);
    return line;
}

int main(void)
{
    int fd = open("test.txt", O_RDONLY);
    printf("fd     : %d\n", fd);
    
    char *line = NULL;
    while ((line = get_next_line(fd)) != NULL) {
        printf("line: %s", line);
        free(line);  // Free the allocated memory
    }

    close(fd);
    return (0);
}