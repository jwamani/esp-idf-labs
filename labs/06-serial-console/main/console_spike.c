#include <stdio.h>
#include <string.h>

#include "esp_console.h"
#include "esp_log.h"

static const char *TAG = "SPIKE";

/* temporary spike: just enough REPL to test Wokwi's serial monitor
   (echo, backspace, history with up/down, tab completion) before we
   migrate the management CLI to esp_console */

static int cmd_hello(int argc, char **argv)
{
    printf("hello from the spike REPL\n");
    return 0;
}

static int cmd_ping(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "now") == 0) {
        printf("pong (with argument)\n");
    } else {
        printf("pong\n");
    }
    return 0;
}

void app_main(void)
{
    esp_console_repl_config_t repl_config = ESP_CONSOLE_REPL_CONFIG_DEFAULT();
    repl_config.prompt = "CoCIS> ";
    repl_config.max_history_len = 10;

    esp_console_dev_uart_config_t uart_config = ESP_CONSOLE_DEV_UART_CONFIG_DEFAULT();

    esp_console_repl_t *repl = NULL;
    ESP_ERROR_CHECK(esp_console_new_repl_uart(&uart_config, &repl_config, &repl));
    ESP_ERROR_CHECK(esp_console_register_help_command());

    const esp_console_cmd_t commands[] = {
        { .command = "hello", .help = "prints a greeting", .func = &cmd_hello },
        { .command = "ping",  .help = "answers pong; try: ping now", .func = &cmd_ping },
    };

    for (size_t i = 0; i < sizeof commands / sizeof commands[0]; i++) {
        ESP_ERROR_CHECK(esp_console_cmd_register(&commands[i]));
    }

    ESP_LOGI(TAG, "spike REPL starting: test echo, backspace, up/down, tab");
    ESP_ERROR_CHECK(esp_console_start_repl(repl));
}
