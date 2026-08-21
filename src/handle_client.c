#include "headers.h"
#include "handle_client_functions.h"
#include "handle_client.h"

int handle_client_interaction(int client_sockfd, FILE *server_log, client_session_id_t *client_session)
{
    char recv_buffer[1024];
    char line_buffer[4096];
    size_t line_len = 0;

    run_introduce_asciisocket(client_sockfd);

    send_prompt(client_sockfd);

    while (1)
    {
        ssize_t n = recv(client_sockfd, recv_buffer, sizeof(recv_buffer), 0);

        if (n == 0)
        {
            fprintf(server_log, "[%s] [WARN] (DISCONNECTED) IP='%s' PORT='%d' ID='%d'\n", get_timestamp(), client_session->ip, client_session->port, client_session->id);
            break;
        }

        if (n < 0)
        {
            fprintf(server_log, "[%s] [ERROR] (RECV) IP='%s' PORT='%d' ID='%d' ERROR='%s'\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, strerror(errno));
            break;
        }

        for (ssize_t i = 0; i < n; i++)
        {
            char c = recv_buffer[i];

            line_buffer[line_len++] = c;

            if (c == '\n')
            {
                line_buffer[line_len - 1] = '\0';

                fprintf(server_log, "[%s] [INFO] (RECV) IP='%s' PORT='%d' ID='%d' BYTES='%zd' DATA='%s'\n", get_timestamp(), client_session->ip, client_session->port, client_session->id, n, line_buffer);

                char buffer[4096];

                strcpy(buffer, line_buffer);

                command_state_t parse_status = parse_command(buffer);

                if (parse_status == QUIT_OK)
                {
                    run_quit_command(client_sockfd, server_log, client_session);
                    close(client_sockfd);
                    return 0;
                }

                else if (parse_status == COMMAND_NOT_FOUND_OK)
                {
                    run_command_not_found_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                line_len = 0;
            }
        }
    }
}

