#include "Generator.h"

FILE* out_file;


struct Context {
	struct SymList syms;
	struct Context* prev;
};

struct Context *ctx;


static struct Context* init_ctx(struct Context* prev) {
	struct Context* ctx = malloc(sizeof(struct Context));
	if (ctx == NULL) {
		printf("Allocation failure\n");
		exit(EXIT_FAILURE);
	}
	ctx->prev = prev;
	ctx->syms.data = malloc(sizeof(char*));
	if (ctx->syms.data == NULL) {
		printf("Allocation failure\n");

		exit(EXIT_FAILURE);
	}
	ctx->syms.len = 0;
	ctx->syms.cap = 1;
}

static int find_sym(char const* name) {
	int i;
	for (i = 0; i < ctx->syms.len; ++i) {
		if (!strcmp(ctx->syms.data[i], name)) { return i; }
	}
	return -1;
}

static int add_sym(char const* name) {
	if (ctx->syms.len > ctx->syms.cap) {
		ctx->syms.cap *= 2;
		char* ndata = realloc(ctx->syms.data, sizeof(char*) * ctx->syms.cap);
		if (!ndata) {
			printf("(Re)allocation failure\n");
			exit(EXIT_FAILURE);
		}
		ctx->syms.data = ndata;
	}
	ctx->syms.data[ctx->syms.len++] = name;
}

void generator_init(char const* out_path) {
	out_file = fopen(out_path, "wt");
	ctx = init_ctx(NULL);
}

void gen_stmt();

void gen_expr() {
	switch (token.type) {
	case TOK_KEYW:
		switch (token.keyword) {
		case KW_AUTO:
			do {
				lexer_next();
				add_sym(token.identifier);
			} while (token.type == TOK_PUNC && token.punctuator == PN_COMMA);
			break;
		case KW_GOTO:
			lexer_next();
			fprintf(out_file, "jmp %s\n", token.identifier);
			lexer_next();
			break;
		case KW_RETURN:
			lexer_next();
			gen_expr();
			fputs(out_file, "ret\n");
			break;
		}
		break;
	case TOK_IDENT:
	case TOK_PUNC:
		if (token.punctuator == PN_SEMICOLON) {
			lexer_next();
			return;
		}
		fputs(out_file, "mov eax, ");
		gen_stmt();
		fputchar(out_file, '\n');
		break;
	case TOK_NONE:
		break;
	default:
		fprintf(stderr, "Malformed expression\n");
		exit(EXIT_FAILURE);
	}
}

void gen_stmt() {
	switch (token.type) {
	case TOK_CONST:
		fputs(out_file, "%lld", token.constant);
		lexer_next();
		break;
	case TOK_IDENT:
		if (ctx->prev == NULL) {
			fputs(out_file, token.identifier);
		}
		else {
			int i = find_sym(token.identifier);
			if (i = -1) {
				fprintf(stderr, "Symbol undefined\n");
				exit(EXIT_FAILURE);
			}
			fprintf(out_file, "[esp - %i]", i * 8); // on stack
		}
		lexer_next();
		break;
	case TOK_PUNC:
		if (token.punctuator == PN_BRACE_L) {
			fputs(out_file, "push eax\n");
			lexer_next();
			gen_expr();
			fputs(out_file, "eax");
			lexer_next();
		}
		else if (token.punctuator == PN_CURLY_L) {
			lexer_next();
			ctx = init_ctx(ctx);
			while (token.type != TOK_PUNC || token.punctuator != PN_CURLY_R) {
				gen_expr();
			}
			lexer_next();
			//struct Context* back = ctx;
			ctx = ctx->prev;
		}
		else {
			fprintf(stderr, "Malformed statement\n");
			exit(EXIT_FAILURE);
		}
		break;
	}
}