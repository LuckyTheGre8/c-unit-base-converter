#ifndef CLI_IO_H
#define CLI_IO_H

#include <stdbool.h>
#include <stddef.h>

typedef enum {
    CLI_READ_OK = 0,
    CLI_READ_EOF,
    CLI_READ_EMPTY,
    CLI_READ_INVALID
} cli_read_status_t;

/**
 * Read a line from stdin, stripping the trailing newline and flushing any
 * remaining characters on overly long lines.
 */
cli_read_status_t cli_read_line(const char *prompt, char *buf, size_t buf_size);

/**
 * Read an integer within [min_val, max_val] from stdin.
 */
cli_read_status_t cli_read_int(const char *prompt, int min_val, int max_val, int *out_val);

/**
 * Read a finite double-precision floating-point number from stdin.
 */
cli_read_status_t cli_read_double(const char *prompt, double *out_val);

/**
 * Read a trimmed non-empty token from stdin.
 */
cli_read_status_t cli_read_token(const char *prompt, char *buf, size_t buf_size);

#endif /* CLI_IO_H */
