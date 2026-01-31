#include "global.h"

char lexbuf[BSIZE];
int lineno = 1;
int tokenval = NONE;
int lookahead;

int lexan(void)
{
    int t;

    while (1)
    {
        t = getchar();

        if (t == ' ' || t == '\t')
            ; // Skip whitespace
        else if (t == '\n')
            lineno = lineno + 1;
        else if (t == '^') {
            // Required comment: ignore until end of line
            while ((t = getchar()) != '\n' && t != EOF)
                ; // Skip everything until newline
            if (t == '\n')
                lineno = lineno + 1;
        }
        else if (t == '%') {
            // required comment: ignore until another %
            while (1) {
                t = getchar();
                if (t == EOF)
                    error("Unterminated comment");
                if (t == '\n')
                    lineno = lineno + 1;
                else if (t == '%')
                    break; // End of comment found
            }
        }
        else if (isdigit(t))
        {
            ungetc(t, stdin);
            scanf("%d", &tokenval);
            return NUM;
        }
        else if (isalpha(t))
        {
            int p, b = 0;
            while (isalnum(t))
            {
                lexbuf[b] = t;
                t = getchar();
                b = b + 1;
                if (b >= BSIZE)
                    error("compiler error");
            }

            lexbuf[b] = EOS;
            if (t != EOF)
                ungetc(t, stdin);
            p = lookup(lexbuf);
            if (p == 0)
                p = insert(lexbuf, ID);
            tokenval = p;
            return symtable[p].token;
        }
        else if (t == EOF)
            return DONE;
        else
        {
            tokenval = NONE;
            return t;
        }
    }
}
