/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <dirent.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "../G-CPE-101-STG-1-1-myprintf-10/my.h"

char get_file_type(mode_t mode)
{
    if (S_ISREG(mode))
        return 'f';
    if (S_ISDIR(mode))
        return 'd';
    if (S_ISLNK(mode))
        return 'l';
    if (S_ISCHR(mode))
        return 'c';
    if (S_ISBLK(mode))
        return 'b';
    if (S_ISFIFO(mode))
        return 'p';
    return '?';
}

void major_minor(struct stat st){
     if (S_ISCHR(st.st_mode) || S_ISBLK(st.st_mode)) {
        printf("Minor: %u\n", minor(st.st_rdev));
        printf("Major: %u\n", major(st.st_rdev));
    } else {
        printf("Minor: N/A\n");
        printf("Major: N/A\n");
    }
}

char *name_file(char * str, char specifier)
{
    int i = 0;
    int cut = 0;
    int cmpt = 0;
;    char *new_str;

    if (str[i] == specifier)
        i++;
    for (; str[i] != '\0'; i++)
    {
        if (str[i - 1] == specifier) {
            cut = i;
            cmpt = 0;
        }
        cmpt++;
    }
    new_str = malloc(sizeof(char) * cmpt);
    for (int z = 0; z < cmpt; z++){
        new_str[z] = str[cut];
        cut++;
    }
    return new_str;
}

char *path_file(char * str, char specifier)
{
    int i = 0;
    int cut = 0;
    int cmpt = 0;
;    char *new_str;

    if (str[i] == specifier)
        i++;
    for (; str[i] != '\0'; i++) {
        if (str[i] == specifier) {
            cmpt = i;
        }
    }
    new_str = malloc(sizeof(char) * cmpt);
    for (int z = 0; z < cmpt + 1; z++){
        new_str[z] = str[z];
    }
    return new_str;
}

int main(int argc, char **argv)
{
    char *file_name;
    struct stat s1;

    if (argc != 2)
        return 84;
    stat(argv[1], &s1);
    file_name = name_file(argv[1], '/');
    my_printf("Name: %s\n", file_name);
    my_printf("Type: %c\n", get_file_type(s1.st_mode));
    my_printf("Inode: %d\n", s1.st_ino);
    my_printf("Hard Link: %d\n", s1.st_nlink);
    my_printf("Size: %d\n", s1.st_size);
    my_printf("Allocated space: %d\n", s1.st_blocks * 512);
    major_minor(s1);
    my_printf("UID: %d\n", s1.st_uid);
    my_printf("GID: %d\n", s1.st_gid);
}