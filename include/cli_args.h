#ifndef CLI_ARGS_H
#define CLI_ARGS_H

/**
 * Handle command-line arguments when argc > 1.
 * Returns process exit code (0 on success, non-zero on error).
 */
int cli_handle_args(int argc, char *argv[]);

#endif /* CLI_ARGS_H */
