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

                else if (parse_status == HELP_OK)
                {
                    run_help_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == CLEAR_OK)
                {
                    run_clear_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BAT_OK)
                {
                    run_asciiart_bat_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BEAR_OK)
                {
                    run_asciiart_bear_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BEAVER_OK)
                {
                    run_asciiart_beaver_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BIRD_OK)
                {
                    run_asciiart_bird_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BISON_OK)
                {
                    run_asciiart_bison_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == CAMEL_OK)
                {
                    run_asciiart_camel_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == CAT_OK)
                {
                    run_asciiart_cat_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == COW_OK)
                {
                    run_asciiart_cow_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == DOG_OK)
                {
                    run_asciiart_dog_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == DOLPHIN_OK)
                {
                    run_asciiart_dolphin_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == ELEPHANT_OK)
                {
                    run_asciiart_elephant_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == FISH_OK)
                {
                    run_asciiart_fish_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == FROG_OK)
                {
                    run_asciiart_frog_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == HORSE_OK)
                {
                    run_asciiart_horse_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == MONKEY_OK)
                {
                    run_asciiart_monkey_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == RABBIT_OK)
                {
                    run_asciiart_rabbit_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == RHINO_OK)
                {
                    run_asciiart_rhino_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BRIDGE_OK)
                {
                    run_asciiart_bridge_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BUILDING_OK)
                {
                    run_asciiart_building_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == CASTLE_OK)
                {
                    run_asciiart_castle_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == CHURCH_OK)
                {
                    run_asciiart_church_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == HOUSE_OK)
                {
                    run_asciiart_house_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == TEMPLE_OK)
                {
                    run_asciiart_temple_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == LAPTOP_OK)
                {
                    run_asciiart_laptop_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == DESKTOP_OK)
                {
                    run_asciiart_desktop_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == SERVER_OK)
                {
                    run_asciiart_server_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == APPLE_OK)
                {
                    run_asciiart_apple_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BEER_OK)
                {
                    run_asciiart_beer_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == COFFEE_OK)
                {
                    run_asciiart_coffee_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BEACH_OK)
                {
                    run_asciiart_beach_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == DESERT_OK)
                {
                    run_asciiart_desert_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == ISLAND_OK)
                {
                    run_asciiart_island_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == MOUNTAIN_OK)
                {
                    run_asciiart_mountain_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == RAIN_OK)
                {
                    run_asciiart_rain_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == AIRPLANE_OK)
                {
                    run_asciiart_airplane_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BIKE_OK)
                {
                    run_asciiart_bike_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == BOAT_OK)
                {
                    run_asciiart_boat_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
                }

                else if (parse_status == CAR_OK)
                {
                    run_asciiart_car_command(client_sockfd, server_log, client_session);
                    send_prompt(client_sockfd);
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

