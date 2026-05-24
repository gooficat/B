#include "B.h"


int main() {
	lexer_init("./tests/zero.b");
	lexer_next();
	generator_init("./out/zero.asm");
	while (token.type != TOK_NONE)
		gen_stmt();

	return 0;
}