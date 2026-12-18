
#include "header.h"

void header(char *p, FILE *fd, char *key)
{
    int keylen = strlen(key);
    int c = 0, i = 0;

    char s[100], path[200];
    FILE *fs;
    int ch;
    char end;

    while(*p)
    {
        if(*p == '#')
        {
            c = 0;

            while(*p == key[c])
            {
                c++;
                p++;
            }

            if(c == keylen)
            {
                while(*p == ' ' || *p == '\t')
                    p++;

                if(*p == '<' || *p == '"')
                {
                    if(*p == '<')
                        end = '>';
                    else
                        end = '"';

                    p++;
                    i = 0;

                    while(*p != end && *p != '\0' && i < 99)
                    {
                        s[i++] = *p;
                        p++;
                    }

                    s[i] = '\0';

                    if(*p == end)
                    {
                        if(end == '"')
                        {
                            // First search in current directory
                            fs = fopen(s, "r");

                            // If not found, search in /usr/include
                            if(fs == NULL)
                            {
                                strcpy(path, "/usr/include/");
                                strcat(path, s);

                                fs = fopen(path, "r");
                            }
                        }
                        else
                        {
                            // Directly search in /usr/include
                            strcpy(path, "/usr/include/");
                            strcat(path, s);

                            fs = fopen(path, "r");
                        }

                        if(fs == NULL)
                        {
                            printf("Header file not found: %s\n", s);
                            return;
                        }

                        while((ch = fgetc(fs)) != EOF)
                            fputc(ch, fd);

                        fclose(fs);
                    }
                }
            }
        }

        if(*p)
            p++;
    }
}

