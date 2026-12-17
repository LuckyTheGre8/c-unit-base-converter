#include "cli_io.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void flush_stdin_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void trim_inplace(char *s) {
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
    size_t start = 0;
    while (s[start] != '\0' && isspace((unsigned char)s[start])) {
        start++;
    }
    if (start > 0) {
        memmove(s, s + start, len - start + 1);
    }
}

cli_read_status_t cli_read_line(const char *prompt, char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return CLI_READ_INVALID;
    }
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buf, (int)buf_size, stdin) == NULL) {
        buf[0] = '\0';
        return CLI_READ_EOF;
    }

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else if (len == buf_size - 1) {
        flush_stdin_line();
    }

    trim_inplace(buf);
    if (buf[0] == '\0') {
        return CLI_READ_EMPTY;
    }
    return CLI_READ_OK;
}

cli_read_status_t cli_read_int(const char *prompt, int min_val, int max_val, int *out_val) {
    if (out_val == NULL) {
        return CLI_READ_INVALID;
    }
    char line[128];
    cli_read_status_t st = cli_read_line(prompt, line, sizeof(line));
    if (st != CLI_READ_OK) {
        return st;
    }

    char *end = NULL;
    errno = 0;
    long v = strtol(line, &end, 10);
    if (errno != 0 || end == line || *end != '\0') {
        return CLI_READ_INVALID;
    }
    if (v < (long)min_val || v > (long)max_val) {
        return CLI_READ_INVALID;
    }

    *out_val = (int)v;
    return CLI_READ_OK;
}

cli_read_status_t cli_read_double(const char *prompt, double *out_val) {
    if (out_val == NULL) {
        return CLI_READ_INVALID;
    }
    char line[128];
    cli_read_status_t st = cli_read_line(prompt, line, sizeof(line));
    if (st != CLI_READ_OK) {
        return st;
    }

    char *end = NULL;
    errno = 0;
    double v = strtod(line, &end);
    if (errno != 0 || end == line || *end != '\0' || !isfinite(v)) {
        return CLI_READ_INVALID;
    }

    *out_val = v;
    return CLI_READ_OK;
}

cli_read_status_t cli_read_token(const char *prompt, char *buf, size_t buf_size) {
    return cli_read_line(prompt, buf, buf_size);
}
