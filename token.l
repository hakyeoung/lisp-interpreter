%{
#include <stdlib.h>
#include "data.h"
#include "y.tab.h"
%}
digit   [0-9]
alpha   [a-zA-Z]
symbol  [-+*/%=<>]
%%
-?{digit}+    {yylval.ival = atoi(yytext); return NUM;}
{alpha}({alpha}|{digit})*   {yylval.sval = yytext; return VAR;}
"!" {yylval.sval = yytext; return SYM;}
"=="    {yylval.sval = yytext; return SYM;}
"!="    {yylval.sval = yytext; return SYM;}
"<="    {yylval.sval = yytext; return SYM;}
">="    {yylval.sval = yytext; return SYM;}
"&&"    {yylval.sval = yytext; return SYM;}
"||"    {yylval.sval = yytext; return SYM;}
{symbol}    {yylval.sval = yytext; return SYM;}
"(" {return '(';}
")" {return ')';}
[ \t\r\n]   {}
"#t" {yylval.ival = 1; return BOOL;}
"#f" {yylval.ival = 0; return BOOL;}
.   { fprintf(stderr, "'%c' illegal\n", yytext[0]); exit(-1);}
%%
int yywrap() { return 1; }