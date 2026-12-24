/* Block comments, written from the Move lexical specification: slash-star to the matching star-slash, nestable. */
#include "tree_sitter/parser.h"

#include <wctype.h>

enum TokenType {
    BLOCK_COMMENT,
    UNTERMINATED_BLOCK_COMMENT,
};

void *tree_sitter_move_external_scanner_create(void) { return NULL; }

void tree_sitter_move_external_scanner_destroy(void *payload) { (void)payload; }

unsigned tree_sitter_move_external_scanner_serialize(void *payload, char *buffer) {
    (void)payload;
    (void)buffer;
    return 0;
}

void tree_sitter_move_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {
    (void)payload;
    (void)buffer;
    (void)length;
}

bool tree_sitter_move_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
    (void)payload;
    if (!valid_symbols[BLOCK_COMMENT]) {
        return false;
    }

    /* A line feed is a `newline` node, which the internal lexer produces. ~keep */
    while (lexer->lookahead != '\n' && iswspace((wint_t)lexer->lookahead)) {
        lexer->advance(lexer, true);
    }

    if (lexer->lookahead != '/') {
        return false;
    }
    lexer->advance(lexer, false);
    if (lexer->lookahead != '*') {
        return false;
    }
    lexer->advance(lexer, false);

    size_t depth = 1;
    while (depth > 0) {
        if (lexer->eof(lexer)) {
            /*
             * No rule takes this token, so the rest of the file is one error. Returning false would rescan to the end
             * from every later opener, which is quadratic. ~keep
             */
            lexer->result_symbol = UNTERMINATED_BLOCK_COMMENT;
            return true;
        }
        int32_t current = lexer->lookahead;
        lexer->advance(lexer, false);
        if (current == '*' && lexer->lookahead == '/') {
            lexer->advance(lexer, false);
            depth--;
        } else if (current == '/' && lexer->lookahead == '*') {
            lexer->advance(lexer, false);
            depth++;
        }
    }

    lexer->result_symbol = BLOCK_COMMENT;
    return true;
}
