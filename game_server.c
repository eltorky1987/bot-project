#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>

int level = 0;

void send_msg(int client, const char *msg) {
    send(client, msg, strlen(msg), 0);
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in addr;
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(4444);

    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 1);

    printf("Server running on port 4444...\n");

    client_fd = accept(server_fd, NULL, NULL);

    send_msg(client_fd, "Enter password:\n");

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        read(client_fd, buffer, sizeof(buffer));

        // تنظيف الإدخال
        buffer[strcspn(buffer, "\n")] = 0;

        printf("Client: %s\n", buffer);

        // 🔐 LEVEL 0 - LOGIN
        if (level == 0) {
            if (strncmp(buffer, "admin123", strlen("admin123")) == 0 &&
                strlen(buffer) == strlen("admin123")) {

                send_msg(client_fd, "Access Granted!\nType 'help'\n");
                level = 1;
            } else {
                send_msg(client_fd, "Wrong password!\n");
            }
            continue;
        }

        // 🟢 LEVEL 1
        if (level == 1) {
            if (strcmp(buffer, "help") == 0) {
                send_msg(client_fd, "Commands: scan | exploit 1337\n");
            }
            else if (strcmp(buffer, "scan") == 0) {
                send_msg(client_fd, "Found hidden service on port 1337\n");
            }
            else if (strcmp(buffer, "exploit 1337") == 0) {
                send_msg(client_fd, "Exploitation success!\nLevel 2 unlocked\n");
                level = 2;
            }
            else {
                send_msg(client_fd, "Unknown command\n");
            }
        }

        // 🟡 LEVEL 2
        else if (level == 2) {
            if (strcmp(buffer, "decrypt") == 0) {
                send_msg(client_fd, "Encrypted: U2VjcmV0\n");
            }
            else if (strcmp(buffer, "solve Secret") == 0) {
                send_msg(client_fd, "Correct!\nLevel 3 unlocked\n");
                level = 3;
            }
            else {
                send_msg(client_fd, "Hint: decrypt then solve\n");
            }
        }

        // 🔴 LEVEL 3
        else if (level == 3) {
            if (strcmp(buffer, "getflag") == 0) {
                send_msg(client_fd, "FLAG{real_ctf_master}\n");
            } else {
                send_msg(client_fd, "Try: getflag\n");
            }
        }
    }

    return 0;
}
