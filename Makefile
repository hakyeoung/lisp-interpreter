main: y.tab.c lex.yy.c data.c env.c eval.c bop.c main.c
	gcc y.tab.c lex.yy.c env.c eval.c main.c data.c bop.c -o main

y.tab.c: parse.y data.h env.h eval.h bop.h
	bison -d -y parse.y

lex.yy.c: token.l y.tab.c data.h bop.h
	flex token.l

clean:
	rm -f main main.exe y.tab.c y.tab.h lex.yy.c