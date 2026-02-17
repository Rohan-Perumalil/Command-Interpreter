#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "parser.h"
#include "lexer.h"
#include "command.h"

 //HELPER FUNCTIONS FOR PARSING OPERANDS

/**
 * parse_variable_operand - Parse a register operand (e.g., "x5")
 * 
 * @parser: Parser context
 * @return: Register number (0-31) or -1 on error
 * 
 * Sets parser->had_error = true if token is not a valid register
 * Consumes the token on success
 */
static int parse_variable_operand(Parser *parser) {
    Token tok = lexer_current_token(parser->lexer);
    
    if (tok.type != TOKEN_VARIABLE) {
        parser->had_error = true;
        return -1;
    }
    
    // Extract register number from "xN" format
    // tok.text is guaranteed to start with 'x' by lexer
    int reg_num = atoi(&tok.text[1]);
    
    if (reg_num < 0 || reg_num > 31) {
        parser->had_error = true;
        return -1;
    }
    
    lexer_next_token(parser->lexer);
    return reg_num;
}

/**
 * parse_imm - Parse an immediate (numeric) value
 * 
 * @parser: Parser context
 * @return: 64-bit immediate value (0 on error)
 * 
 * Sets parser->had_error = true if token is not a number
 * Consumes the token on success
 */
static int64_t parse_imm(Parser *parser) {
    Token tok = lexer_current_token(parser->lexer);
    
    if (tok.type != TOKEN_NUMBER) {
        parser->had_error = true;
        return 0;
    }
    
    int64_t value = tok.value;
    lexer_next_token(parser->lexer);
    return value;
}

/**
 * parse_var_or_imm - Parse either a register or immediate value
 * 
 * @parser: Parser context
 * @reg_num: Output pointer for register number (if register)
 * @imm: Output pointer for immediate value (if number)
 * @return: true if register was parsed, false if immediate was parsed
 * 
 * This is used for operands that can be either a register or constant
 */
static bool parse_var_or_imm(Parser *parser, int *reg_num, int64_t *imm) {
    Token tok = lexer_current_token(parser->lexer);
    
    if (tok.type == TOKEN_VARIABLE) {
        *reg_num = parse_variable_operand(parser);
        return true;  // Is register
    } else if (tok.type == TOKEN_NUMBER) {
        *imm = parse_imm(parser);
        return false;  // Is immediate
    } else {
        parser->had_error = true;
        return false;
    }
}

/**
 * parse_base - Parse a print base specifier ('d', 'x', or 'b')
 * 
 * @parser: Parser context
 * @return: PrintBase enum value
 */
static PrintBase parse_base(Parser *parser) {
    Token tok = lexer_current_token(parser->lexer);
    
    if (tok.type != TOKEN_IDENTIFIER) {
        parser->had_error = true;
        return PRINT_DECIMAL;
    }
    
    PrintBase base;
    if (strcmp(tok.text, "d") == 0) {
        base = PRINT_DECIMAL;
    } else if (strcmp(tok.text, "x") == 0) {
        base = PRINT_HEX;
    } else if (strcmp(tok.text, "b") == 0) {
        base = PRINT_BINARY;
    } else if (strcmp(tok.text, "s") == 0) {
        base = PRINT_STRING;  // Week 3
    } else {
        parser->had_error = true;
        return PRINT_DECIMAL;
    }
    
    lexer_next_token(parser->lexer);
    return base;
}
