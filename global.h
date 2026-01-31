#ifndef GLOBAL_H
#define GLOBAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BSIZE 128
#define NONE -1
#define EOS '\0'

#define STRMAX 999
#define SYMMAX 100

#define NUM 256
#define DIV 257
#define MOD 258
#define ID 259
#define DONE 260
//phase4
#define IF 261
#define THEN 262
#define WHILE 263
#define DO 264
#define BEGIN 265
#define END 266
#define ELSE 267


//phase4B
#define FUNCTION 268
#define MAIN 269


extern FILE *input, *output, *err;
    
void init(void);
void parse(void);
void init(void);
void error(char *m);
int lookup(char s[]);
int insert(char s[], int tok);
int lexan(void);
void expr(void);
void term(void);
void factor(void);
void match(int );
void emit(int, int);

//phase 4
void stmt(void);
void code_segment(void);

void if1(int);
void if2(int);
void w1(int);
void w2(int);
void w3(int);
//



// Phase 4B
void prog(void);
void Dec(void);
void funcdec(void);
void Mainfun(void);
void rest(void);
void stmt(void);
void code_segment(void);
void func1(void);
void func2(void);
void func3(void);
void main1(void);
void main2(void);
//


extern int tokenval;
extern int lookahead;
extern int lineno;





struct entry
{
    char *lexptr;
    int token;
};

extern struct entry symtable[];
#endif
