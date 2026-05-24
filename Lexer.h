#ifndef LEXER_H
#define LEXER_H

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>

#define LINE_MAX 512

enum TokenType {
	TOK_NONE,
	TOK_CONST,
	TOK_KEYW,
	TOK_PUNC,
	TOK_IDENT,
};


enum Keyword {
	KW_GOTO,
	KW_RETURN,
	KW_AUTO,
};

enum Punctuator {
	PN_BRACE_L,
	PN_BRACE_R,
	PN_CURLY_L,
	PN_CURLY_R,
	PN_SEMICOLON,
	PN_COLON,
	PN_COMMA,
};

struct Token {
	enum TokenType type;
	union {
		long long constant;
		char identifier[32];
		enum Keyword keyword;
		enum Punctuator punctuator;
	};
};

char const* const KEYWORDS[];
char const PUNCTUATORS[];

extern struct Token token;

void lexer_init(char const* path);

void lexer_next();

#endif