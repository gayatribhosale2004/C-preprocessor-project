
#include "header.h"

// Macro handling

char macro_name[100][50];
char macro_value[100][256];

char macro_param[100][10][50];
int param_count[100];
int function_macro[100];

int count = 0;


// Check identifier character
int is_identifier(char ch)
{
    if((ch >= 'A' && ch <= 'Z') ||
       (ch >= 'a' && ch <= 'z') ||
       (ch >= '0' && ch <= '9') ||
       ch == '_')
        return 1;

    return 0;
}


// Store macro names, values and arguments
void macro(char *p, FILE *fd)
{
    char *q = p, *start, *temp;
    char line[512];
    int i, n, v, k;

    while(*q)
    {
        start = q;
        i = 0;

        while(*q && *q != '\n')
        {
            if(i < 511)
                line[i++] = *q;

            q++;
        }

        line[i] = '\0';

        if(*q == '\n')
            q++;

        temp = line;

        while(*temp == ' ' || *temp == '\t')
            temp++;

        // Ignore include lines
        if(strncmp(temp, "#include", 8) == 0)
        {
            temp = start;

            while(temp < q)
            {
                if(*temp != '\n')
                    *temp = ' ';

                temp++;
            }
        }

        // Check for define
        else if(strncmp(temp, "#define", 7) == 0)
        {
            temp += 7;

            while(*temp == ' ' || *temp == '\t')
                temp++;

            n = 0;
            v = 0;

            // Store macro name
            while(is_identifier(*temp) && *temp != '\0')
            {
                if(n < 49)
                    macro_name[count][n++] = *temp;

                temp++;
            }

            macro_name[count][n] = '\0';

            param_count[count] = 0;
            function_macro[count] = 0;

            // Check for function-like macro
            if(*temp == '(')
            {
                function_macro[count] = 1;
                temp++;

                while(*temp && *temp != ')')
                {
                    while(*temp == ' ' || *temp == '\t')
                        temp++;

                    k = 0;

                    while(is_identifier(*temp))
                    {
                        if(k < 49)
                            macro_param[count][param_count[count]][k++] = *temp;

                        temp++;
                    }

                    macro_param[count][param_count[count]][k] = '\0';

                    if(k > 0)
                        param_count[count]++;

                    while(*temp == ' ' || *temp == '\t')
                        temp++;

                    if(*temp == ',')
                        temp++;
                    else
                        break;
                }

                if(*temp == ')')
                    temp++;
            }

            // Skip spaces before macro value
            while(*temp == ' ' || *temp == '\t')
                temp++;

            // Store macro value
            while(*temp && *temp != '\n')
            {
                if(v < 255)
                    macro_value[count][v++] = *temp;

                temp++;
            }

            macro_value[count][v] = '\0';

            count++;

            // Remove complete define line
            temp = start;

            while(temp < q)
            {
                if(*temp != '\n')
                    *temp = ' ';

                temp++;
            }
        }
    }

    // Perform macro replacement
    replace(p, fd);
}


// Read arguments of function-like macro
int get_arguments(char **p, char args[10][256], int *argc)
{
    int depth = 0;
    int i = 0;
    char quote = 0;

    *argc = 0;

    if(**p != '(')
        return 0;

    (*p)++;

    while(**p)
    {
        char ch = **p;

        if(quote)
        {
            args[*argc][i++] = ch;

            if(ch == quote)
                quote = 0;
        }
        else if(ch == '"' || ch == '\'')
        {
            quote = ch;
            args[*argc][i++] = ch;
        }
        else if(ch == '(')
        {
            depth++;
            args[*argc][i++] = ch;
        }
        else if(ch == ')')
        {
            if(depth == 0)
            {
                args[*argc][i] = '\0';

                if(i > 0 || *argc > 0)
                    (*argc)++;

                (*p)++;
                return 1;
            }

            depth--;
            args[*argc][i++] = ch;
        }
        else if(ch == ',' && depth == 0)
        {
            args[*argc][i] = '\0';

            (*argc)++;

            if(*argc >= 10)
                return 0;

            i = 0;
        }
        else
        {
            args[*argc][i++] = ch;
        }

        if(i >= 255)
            return 0;

        (*p)++;
    }

    return 0;
}


// Macro replacement
void replace(char *p, FILE *fd)
{
    char word[50];
    char args[10][256];

    char *temp;

    int i, j, k;
    int found, argc;
    int flag;

    while(*p)
    {
        // Skip double quotes and single quotes
        if(*p == '"' || *p == '\'')
        {
            char quote = *p;

            fputc(*p++, fd);

            while(*p && *p != quote)
            {
                if(*p == '\\' && p[1])
                {
                    fputc(*p++, fd);
                    fputc(*p++, fd);
                }
                else
                    fputc(*p++, fd);
            }

            if(*p == quote)
                fputc(*p++, fd);
        }

        // Check identifier
        else if((*p >= 'A' && *p <= 'Z') ||
                (*p >= 'a' && *p <= 'z') ||
                *p == '_')
        {
            i = 0;

            while(is_identifier(*p))
            {
                if(i < 49)
                    word[i++] = *p;

                p++;
            }

            word[i] = '\0';

            found = 0;

            for(j = 0; j < count; j++)
            {
                if(strcmp(word, macro_name[j]) == 0)
                {
                    // Simple macro
                    if(function_macro[j] == 0)
                    {
                        fputs(macro_value[j], fd);
                        found = 1;
                        break;
                    }

                    // Function-like macro
                    temp = p;

                    while(*temp == ' ' || *temp == '\t')
                        temp++;

                    if(*temp == '(')
                    {
                        argc = 0;

                        if(get_arguments(&temp, args, &argc))
                        {
                            if(argc == param_count[j])
                            {
                                // Replace parameters with arguments
                                i = 0;

                                while(macro_value[j][i])
                                {
                                    if((macro_value[j][i] >= 'A' &&
                                        macro_value[j][i] <= 'Z') ||
                                       (macro_value[j][i] >= 'a' &&
                                        macro_value[j][i] <= 'z') ||
                                       macro_value[j][i] == '_')
                                    {
                                        k = 0;

                                        while(is_identifier(macro_value[j][i]))
                                        {
                                            if(k < 49)
                                                word[k++] = macro_value[j][i];

                                            i++;
                                        }

                                        word[k] = '\0';

                                        flag = 0;

                                        for(int a = 0; a < param_count[j]; a++)
                                        {
                                            if(strcmp(word, macro_param[j][a]) == 0)
                                            {
                                                fputs(args[a], fd);
                                                flag = 1;
                                                break;
                                            }
                                        }

                                        if(flag == 0)
                                            fputs(word, fd);
                                    }
                                    else
                                    {
                                        fputc(macro_value[j][i], fd);
                                        i++;
                                    }
                                }

                                p = temp;
                                found = 1;
                                break;
                            }
                        }
                    }
                }
            }

            // If macro is not found
            if(found == 0)
                fputs(word, fd);
        }
        else
        {
            fputc(*p, fd);
            p++;
        }
    }
}

