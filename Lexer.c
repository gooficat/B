#include "Lexer.h"

struct Token token;

char const line[LINE_MAX];
char* skr = line;
FILE* in_file;

char const* const KEYWORDS[]  = {
	"GOTO",
	"RETURN",
	"AUTO",
};

char const PUNCTUATORS[] = {
	'{',
	'}',
	'(',
	')',
	',',
};

static void next_line() {
	fgets(line, LINE_MAX, in_file);
	skr = line;
}

void lexer_init(char const* path) {
	in_file = fopen(path, "rt");
	next_line();
}

void lexer_next() {
	char* l;
	size_t i;
	l = line;
	while (isspace(*skr)) {
		if (*skr == '\n') {
			next_line();
			continue;
		}
		++skr;
	}
	if (*skr == 0) {
		token.type = TOK_NONE;
		return;
	}
	if (isdigit(*skr)) {
		token.type = TOK_CONST;
		token.constant = strtoll(skr, &skr, 0);
		return;
	}
	for (i = 0; i < sizeof PUNCTUATORS / sizeof * PUNCTUATORS; ++i) {
		if (*skr == PUNCTUATORS[i]) {
			token.type = TOK_PUNC;
			token.punctuator = i;
			++skr;
			return;
		}
	}

	for (i = 0; i < sizeof KEYWORDS / sizeof * KEYWORDS; ++i) {
		size_t l = strlen(KEYWORDS[i]);
		if (l > strlen(skr) || isalnum(*(skr + l))) {
			continue;
		}
		if (!strncmp(skr, KEYWORDS[i], l)) {
			token.type = TOK_KEYW;
			token.keyword = i;
			skr += l;
			return;
		}
	}

	i = 0;
	while (isalnum((*(skr + ++i))));

	token.type = TOK_IDENT;
	memcpy(token.identifier, skr, i);
	token.identifier[i] = 0;
	char* t = token.identifier;
	skr += i;
}