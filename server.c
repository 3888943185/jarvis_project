#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9999

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    int opt = 1;

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) exit(EXIT_FAILURE);
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("端口被占用"); exit(EXIT_FAILURE);
    }
    if (listen(server_fd, 3) < 0) exit(EXIT_FAILURE);

    printf(">>> [诺玛中枢] 监听端口 %d，等待真正的受控端接入... <<<\n", PORT);
    
    // 死死等在这里，直到OPPO A5连进来
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        exit(EXIT_FAILURE);
    }

    printf(">>> [诺玛中枢] 受控端已接入！输入指令开始接管：\n");

    while (1) {
        printf("Norma> ");
        fgets(buffer, 1024, stdin);
        buffer[strcspn(buffer, "\n")] = 0;

        if (strcmp(buffer, "exit") == 0) break;
        if (strlen(buffer) == 0) continue;

        send(new_socket, buffer, strlen(buffer), 0);
        usleep(500000); // 停顿0.5秒确保指令下发
    }

    close(new_socket);
    close(server_fd);
    return 0;
}
