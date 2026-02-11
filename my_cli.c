#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <readline/readline.h>
#include <readline/history.h>

#define MAX_COMMANDS 10
#define MAX_CMD_LEN 50

// Список поддерживаемых команд
const char *supported_commands[MAX_COMMANDS] = {
    "list",
    "backup",
    "backstage",
    "backplain",
    "start",
    "stop",
    "status",
    "config",
    "help",
    "version"
};

// Функция для отключения Ctrl-C
void disable_ctrl_c(int sig) {
    printf("\nCtrl-C отключен. Используйте команду 'exit' для выхода.\n");
    rl_on_new_line();
    rl_replace_line("", 0);
    rl_redisplay();
}

// Функция для автодополнения команд
char *command_generator(const char *text, int state) {
    static int list_index, len;
    const char *name;
    
    if (!state) {
        list_index = 0;
        len = strlen(text);
    }
    
    while (list_index < MAX_COMMANDS) {
        name = supported_commands[list_index++];
        if (strncmp(name, text, len) == 0) {
            return strdup(name);
        }
    }
    
    return NULL;
}

// Функция для регистрации автодополнения
char **cli_completion(const char *text, int start, int end) {
    (void)start;
    (void)end;
    
    rl_attempted_completion_over = 1;
    return rl_completion_matches(text, command_generator);
}

// Проверка, является ли команда поддерживаемой
int is_command_supported(const char *cmd) {
    for (int i = 0; i < MAX_COMMANDS; i++) {
        if (strcmp(cmd, supported_commands[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Вывод списка поддерживаемых команд
void print_supported_commands() {
    printf("Поддерживаемые команды:\n");
    for (int i = 0; i < MAX_COMMANDS; i++) {
        printf("  %s\n", supported_commands[i]);
    }
}

// Функция для проверки автодополнения по TAB
void handle_tab_completion(const char *input) {
    int matches = 0;
    char *matched_commands[MAX_COMMANDS];
    int input_len = strlen(input);
    
    if (input_len == 0) {
        return;
    }
    
    // Находим все подходящие команды
    for (int i = 0; i < MAX_COMMANDS; i++) {
        if (strncmp(supported_commands[i], input, input_len) == 0) {
            matched_commands[matches++] = (char *)supported_commands[i];
        }
    }
    
    // Выводим результаты
    if (matches == 1) {
        printf("\n%s", matched_commands[0]);
    } else if (matches > 1) {
        printf("\n");
        for (int i = 0; i < matches; i++) {
            printf("%s\n", matched_commands[i]);
        }
    }
    
    if (matches > 0) {
        printf("\ncli> %s", input);
        fflush(stdout);
    }
}

int main() {
    char *input;
    
    // Отключаем обработку Ctrl-C
    struct sigaction sa;
    sa.sa_handler = disable_ctrl_c;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    
    // Настраиваем автодополнение
    rl_attempted_completion_function = cli_completion;
    
    printf("Добро пожаловать в CLI программу!\n");
    printf("Введите команду (для выхода - 'exit'):\n");
    
    while (1) {
        // Чтение ввода с поддержкой readline
        input = readline("cli> ");
        
        if (!input) {
            break; // EOF
        }
        
        // Удаляем начальные и конечные пробелы
        char *cmd = input;
        while (*cmd == ' ') cmd++;
        
        char *end = cmd + strlen(cmd) - 1;
        while (end > cmd && *end == ' ') end--;
        *(end + 1) = '\0';
        
        // Пропускаем пустые строки
        if (strlen(cmd) == 0) {
            free(input);
            continue;
        }
        
        // Добавляем в историю
        add_history(cmd);
        
        // Проверяем команду exit
        if (strcmp(cmd, "exit") == 0) {
            free(input);
            printf("Выход из программы.\n");
            break;
        }
        
        // Проверяем поддерживаемые команды
        if (is_command_supported(cmd)) {
            printf("Это прекрасная команда!\n");
        } else {
            printf("Это ужасная команда.\n");
            print_supported_commands();
        }
        
        free(input);
    }
    
    return 0;
}
