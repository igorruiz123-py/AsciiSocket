#include "headers.h"
#include "handle_client_functions.h"
#include "server_functions.h"
#include "asciiart.h"
#include "info_messages.h"
#include "error_messages.h"

command_state_t parse_command(char *command)
{
    char *tokens[10];
    int ntokens = 0;

    char *token = strtok(command, " ");

    while (token != NULL && ntokens < 10)
    {
        tokens[ntokens++] = token;
        token = strtok(NULL, " ");
    }

    if (ntokens == 1)
    {
        if (strcmp("help", tokens[0]) == 0)
        {
            return HELP_OK;
        }

        else if (strcmp("close", tokens[0]) == 0)
        {
            return QUIT_OK;
        }
        
        else
        {
            return COMMAND_NOT_FOUND_OK;
        }
    }

    else
    {
        return COMMAND_NOT_FOUND_OK;
    }
}

char* get_timestamp() {
    static char buffer[30];
    time_t now;
    struct tm *local;

    time(&now);
    local = localtime(&now);

    strftime(buffer, sizeof(buffer), "%d/%m/%Y - %H:%M:%S", local);

    return buffer;
}

void send_prompt(int sockfd)
{
    char prompt[64];

    snprintf(prompt, sizeof(prompt), "AsciiSocket@user $ ");

    send(sockfd, prompt, strlen(prompt), 0);    
}

void run_introduce_asciisocket(int sockfd)
{
    send(sockfd, INTRODUCE_ASCII_SOCKET, strlen(INTRODUCE_ASCII_SOCKET), 0);
}

void run_quit_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [INFO] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' CLOSED SESSION SUCCESSFULLY\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(INFO_QUIT_MESSAGE));
    send(sockfd, INFO_QUIT_MESSAGE, strlen(INFO_QUIT_MESSAGE), 0);
}

void run_command_not_found_command(int sockfd, FILE *server_log, client_session_id_t *client_session)
{
    fprintf(server_log, "[%s] [WARN] (SEND) IP='%s' PORT='%d' ID='%d' BYTES='%zu' COMMAND NOT FOUND\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strlen(ERROR_COMMAND_NOT_FOUND));
    send(sockfd, ERROR_COMMAND_NOT_FOUND, strlen(ERROR_COMMAND_NOT_FOUND), 0);
}
