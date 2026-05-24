#ifndef GENERATOR_H
#define GENERATOR_H

#include <stdio.h>
#include "Lexer.h"

struct SymList {
	char** data;
	int len, cap;
};

void generator_init(char const* out_path);
void gen_stmt();
#endif