#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STATES 10
#define MAX_LEN 1000

char equation[MAX_STATES][MAX_LEN];
char regex[MAX_LEN];
int final_states[MAX_STATES];

int states, transitions;
/* Initialize equations */
void initialize_equations()
{
    for(int i = 0; i < states; i++)
        equation[i][0] = '\0';
}

/* Safe append */
void append(char *dest, const char *src)
{
    if(strlen(dest) + strlen(src) >= MAX_LEN - 1)
        exit(0);

    strcat(dest, src);
}

/* Add transition */
void add_transition(int from, char symbol, int to)
{
    char temp[50];

    if(symbol == 'e')
        sprintf(temp, "Q%d", to);
    else
        sprintf(temp, "%cQ%d", symbol, to);

    if(strlen(equation[from]) == 0)
        strcpy(equation[from], temp);
    else
    {
        append(equation[from], "+");
        append(equation[from], temp);
    }
}

/* Apply Arden’s theorem */
void apply_arden(int i)
{
    char loop[MAX_LEN] = "";
    char rest[MAX_LEN] = "";

    char copy[MAX_LEN];
    strcpy(copy, equation[i]);

    if(final_states[i])
    {
        if(strlen(copy) == 0)
            strcpy(copy, "e");
        else
            append(copy, "+e");
    }

    char *token = strtok(copy, "+");

    while(token != NULL)
    {
        char state[10];
        sprintf(state, "Q%d", i);

        if(strstr(token, state))
        {
            char prefix[MAX_LEN] = "";
            char *pos = strstr(token, "Q");

            if(pos)
            {
                int len = pos - token;
                strncpy(prefix, token, len);
                prefix[len] = '\0';
            }

            if(strlen(loop) == 0)
                strcpy(loop, prefix);
            else
            {
                append(loop, "+");
                append(loop, prefix);
            }
        }
        else
        {
            if(strlen(rest) == 0)
                strcpy(rest, token);
            else
            {
                append(rest, "+");
                append(rest, token);
            }
        }

        token = strtok(NULL, "+");
    }

    if(strlen(loop) > 0)
    {
        if(strlen(rest) == 0)
            sprintf(equation[i], "(%s)*", loop);
        else
            sprintf(equation[i], "(%s)*(%s)", loop, rest);
    }
    else
    {
        if(strlen(rest) == 0)
            strcpy(equation[i], final_states[i] ? "e" : "");
        else
            strcpy(equation[i], rest);
    }
}

/* Substitute */
void substitute(int i)
{
    char var[10];
    sprintf(var, "Q%d", i);

    while(1)
    {
        char *pos = strstr(regex, var);
        if(!pos) break;

        char newRegex[MAX_LEN] = "";
        int index = pos - regex;

        strncpy(newRegex, regex, index);
        newRegex[index] = '\0';

        append(newRegex, "(");
        append(newRegex, equation[i]);
        append(newRegex, ")");
        append(newRegex, pos + strlen(var));

        strcpy(regex, newRegex);
    }
}

/* Apply full Arden */
void apply_ardens(int start)
{
    for(int i = 0; i < states; i++)
        apply_arden(i);

    strcpy(regex, equation[start]);

    for(int i = 0; i < states; i++)
        if(i != start)
            substitute(i);
}

/* Simplify */
void simplify()
{
    char temp[MAX_LEN];

    while(strstr(regex, "(e)") != NULL)
    {
        char *pos = strstr(regex, "(e)");
        int idx = pos - regex;

        strncpy(temp, regex, idx);
        temp[idx] = '\0';

        append(temp, "e");
        append(temp, pos + 3);
        strcpy(regex, temp);
    }

    for(int i = 0; regex[i] != '\0'; i++)
    {
        if(regex[i] == 'e' && regex[i+1] != '\0' && regex[i+1] != '+' && regex[i+1] != ')')
        {
            memmove(&regex[i], &regex[i+1], strlen(&regex[i]));
            i--;
        }
        else if(regex[i] != '+' && regex[i] != '(' && regex[i] != 'e' && regex[i+1] == 'e')
        {
            memmove(&regex[i+1], &regex[i+2], strlen(&regex[i+1]));
            i--;
        }
        else if(regex[i] != '(' && regex[i+1] == '(' && regex[i+2] == 'e' && regex[i+3] == ')')
        {
            memmove(&regex[i+1], &regex[i+4], strlen(&regex[i+1]));
            i--;
        }
        else if(regex[i] == '(' && regex[i+1] == 'e' && regex[i+2] == ')' && regex[i+3] != '\0')
        {
            memmove(&regex[i], &regex[i+3], strlen(&regex[i]));
            i--;
        }
    }

    for(int i = 0; regex[i]; i++)
    {
        if(regex[i] == '(' && regex[i+2] == ')' && regex[i+3] == '*')
        {
            regex[i] = regex[i+1];
            memmove(&regex[i+1], &regex[i+3], strlen(&regex[i+1]));
        }
    }

    if(strlen(regex) == 0)
        strcpy(regex, "e");
}

/* MAIN */
int main()
{
    int from, to, start;
    char symbol;

    scanf("%d", &states);
    scanf("%d", &transitions);

    initialize_equations();

    for(int i = 0; i < transitions; i++)
    {
       scanf("%d %c %d", &from, &symbol, &to);
       add_transition(from, symbol, to);
    }

    scanf("%d", &start);

    int finals;
    scanf("%d", &finals);

    for(int i = 0; i < states; i++)
        final_states[i] = 0;

    for(int i = 0; i < finals; i++)
    {
        int f;
        scanf("%d", &f);
        final_states[f] = 1;
    }

    apply_ardens(start);
    simplify();

    printf("%s", regex);

    return 0;
}