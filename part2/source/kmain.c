#include "types.h"
#include "fb.h"
#include "interrupts.h"
#include "hardware_interrupt_enabler.h"
#include "string.h"

#define INPUT_LINE_MAX 256

struct command {
    const char *name;
    void (*function)(char *args);
};

static void cmd_help(char *args);
static void cmd_clear(char *args);
static void cmd_echo(char *args);
static void cmd_version(char *args);

static struct command commands[] = {
    { "help",    cmd_help },
    { "clear",   cmd_clear },
    { "echo",    cmd_echo },
    { "version", cmd_version }
};

static const u32int commands_count = sizeof(commands) / sizeof(commands[0]);

static void print_prompt(void) {
    fb_write_string("myos> ");
}

static void cmd_help(char *args __attribute__((unused))) {
    fb_write_string("Available commands:\n");
    fb_write_string("  help    - Show this help message\n");
    fb_write_string("  clear   - Clear the screen\n");
    fb_write_string("  echo    - Echo text\n");
    fb_write_string("  version - Display OS version\n");
}

static void cmd_clear(char *args __attribute__((unused))) {
    fb_clear();
}

static void cmd_echo(char *args) {
    if (args && *args) {
        fb_write_string(args);
    }
    fb_newline();
}

static void cmd_version(char *args __attribute__((unused))) {
    fb_write_string("MyOS version 0.1 (Worksheet 2 Part 2)\n");
}

static void execute_command(char *input) {
    /* Skip leading spaces */
    while (*input == ' ') {
        input++;
    }

    if (*input == '\0') {
        fb_newline();
        return;
    }

    /* Split into command and args */
    char *command = input;
    char *space = command;

    while (*space && *space != ' ') {
        space++;
    }

    char *args = 0;
    if (*space == ' ') {
        *space = '\0';
        args = space + 1;

        while (*args == ' ') {
            args++;
        }
    }

    u32int i;
    for (i = 0; i < commands_count; i++) {
        if (strcmp(command, commands[i].name) == 0) {
            commands[i].function(args);
            return;
        }
    }

    fb_write_string("Unknown command: ");
    fb_write_string(command);
    fb_newline();
}

void kmain(void) {
    fb_clear();
    fb_write_string("Welcome to MyOS (Worksheet 2 Part 2)\n");
    fb_write_string("Type 'help' for a list of commands.\n");

    interrupts_install_idt();
    enable_hardware_interrupts();

    char line[INPUT_LINE_MAX];

    while (1) {
        print_prompt();
        readline(line, INPUT_LINE_MAX);
        execute_command(line);
    }
}
