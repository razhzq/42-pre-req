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

#ifndef GET_NEXT_LINE_H
#define GET_NEXT_LINE_H


#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <limits.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 3 
#endif


char 	*get_next_line(int fd);
char	*ft_strchr(const char *str, int c);
char *ft_strjoin(char *s1, char *s2);
size_t	ft_strlen(const char *s);
char	*remove_used_data(char *data);
char	*extract_current_line(char *data);
char	*handle_data_read(char *data, char *temp);
char	*read_text_data(int fd, char *data);
char	*ft_substr(const char *s, size_t start, size_t len);
char	*ft_strdup(const char *s);
#endif