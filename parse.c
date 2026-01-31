#include "global.h"

int if_counter = 0;
int while_counter = 0;
int tok = NONE;

void parse(void)
{
    lookahead = lexan();
    
    while (lookahead != DONE) {
        //phase 4B
        if (lookahead == FUNCTION) {
            funcdec();
            match(';');
        }
        // phase4B
        else if (lookahead == MAIN) {
            Mainfun();
            // After main, we should be at the end
            if (lookahead != DONE) {
                error("Unexpected content after main function");
            }
        }

        else {
            stmt();
            match(';');
        }
    }
}

// phase 4B :
//prog(): Entry point for parsing a program
//Dec(): Handles function declarations
//funcdec(): Parses a function declaration
//Mainfun(): Parses the main function
//rest(): handle both assignments and function calls
//func1(): Prints function label
//func2(): Prints the return instruction
//func3(): Prints the call instruction
//main1(): Prints the main function label
//main2(): Prints the exit instruction



void Dec(void)
{
    if (lookahead == FUNCTION) {
        funcdec();
        match(';');
        Dec();
    }
    
}

void funcdec(void)
{
    match(FUNCTION);
    func1();
    match(ID);
    match('(');
    match(')');
    match(BEGIN);
    code_segment();
    match(END);
    func2();
}

void Mainfun(void)
{
    match(MAIN);
    main1();
    match('(');
    match(')');
    match(BEGIN);
    code_segment();
    match(END);
    main2();
}

void rest(void)
{
    if (lookahead == '=') {
        match('=');
        expr();
        fprintf(output, "pop %s\n", symtable[tok].lexptr);
    }
    else if (lookahead == '(') {
        match('(');
        match(')');
        func3();
    }
    else {
        error("Expected '=' or '(' after identifier");
    }
}

void func1(void)
{
    fprintf(output, "%s:\n", symtable[tokenval].lexptr);
}

void func2(void)
{
    fprintf(output, "ret\n");
}

void func3(void)
{
    fprintf(output, "call %s\n", symtable[tok].lexptr);
}

void main1(void)
{
    fprintf(output, "main:\n");
}

void main2(void)
{
    fprintf(output, "exit\n");
}

//-----
void stmt(void)
{
    int current_if_counter;
    int current_while_counter;
    
    switch (lookahead)
    {
        case ID:
            tok = tokenval;  // rest() stuff
            match(ID);
            rest();  // Use the rest() function to handle assignment or function call
            break;
            
            // phase 5
        case IF:
            current_if_counter = if_counter++;  // Save and increment counter for this specific if
            match(IF);
            match('(');
            expr();
            //  if1() - pop r2, cmp r2, 0, be else
            if1(current_if_counter);
            match(')');
            match(THEN);
            stmt();
            
            
            //phase 5 btw
            // Check for ELSE part
            if (lookahead == ELSE) {
                fprintf(output, "b endif%d\n", current_if_counter);
                fprintf(output, "else%d:\n", current_if_counter);
                match(ELSE);
                stmt();
                fprintf(output, "endif%d:\n", current_if_counter);
            } else {
                if2(current_if_counter);
            }
            break;
            
        case WHILE:
            current_while_counter = while_counter++;  // Save and increment counter for this specific while
            // w1() - while:
            w1(current_while_counter);
            match(WHILE);
            match('(');
            expr();
            //  w2() - pop r2, cmp r2, 0, be endwhile
            w2(current_while_counter);
            match(')');
            match(DO);
            stmt();
            // w3() - b while, endwhile:
            w3(current_while_counter);
            break;
            
        case BEGIN:
            // begin CS
            match(BEGIN);
            code_segment();
            match(END);
            break;
            
        // expressions as standalone statements 10 mod 2 etc
        case NUM:
        case '(':
            expr();
            break;
            
        default:
            error("syntax error in statement");
    }
}

void if1(int counter) {
    fprintf(output, "pop r2\ncmp r2, 0\nbe else%d\n", counter);
}

void if2(int counter) {
    fprintf(output, "else%d:\n", counter);
}

void w1(int counter) {
    fprintf(output, "while%d:\n", counter);
}

void w2(int counter) {
    fprintf(output, "pop r2\ncmp r2, 0\nbe endwhile%d\n", counter);
}

void w3(int counter) {
    fprintf(output, "b while%d\nendwhile%d:\n", counter, counter);
}

void code_segment(void)
{
    stmt();
    if (lookahead == ';') {
        match(';');
        if (lookahead != END) // Check if we've reached the end of the code segment
            code_segment();
    }
}

void expr(void)
{
    int t;
    term();

    while (1)
        switch (lookahead)
        {
        case '+':
        case '-':
            t = lookahead;
            match(lookahead);
            term();
            emit(t, NONE);
            continue;
        default:
            return;
        }
}

void term(void)
{
    int t;
    factor();
    while (1)
        switch (lookahead)
        {
        case '*':
        case '/':
        case DIV:
        case MOD:
            t = lookahead;
            match(lookahead);
            factor();
            emit(t, NONE);
            continue;
        default:
            return;
        }
}

void factor(void)
{
    switch (lookahead)
    {
    case '(':
        match('(');
        expr();
        match(')');
        break;
    case NUM:
        emit(NUM, tokenval);
        match(NUM);
        break;
    case ID:
        emit(ID, tokenval);
        match(ID);
        break;
    default:
        error("syntax error");
    }
}

void match(int t)
{
    if (lookahead == t)
        lookahead = lexan();
    else
        error("syntax error");
}
