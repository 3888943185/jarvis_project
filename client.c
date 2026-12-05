#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[1024] = {0};
    
    // 这里的IP请手动改成红米9A的IP
    const char *SERVER_IP = "192.168.1.100"; 
    const int PORT = 9999;

    printf("[OPPO 终端] 启动... 尝试连接诺玛中枢: %s\n", SERVER_IP);

    while (1) {
        if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
            sleep(2); continue;
        }
        
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(PORT);
        inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr);

        if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
            close(sock);
            sleep(2); 
            continue;
        }

        printf("[OPPO 终端] 成功接入诺玛网络！等待指令...\n");
        fflush(stdout);

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            int valread = read(sock, buffer, 1024);
            if (valread <= 0) break; 
            
            printf("\n>>> [收到诺玛指令]: %s\n", buffer);
            fflush(stdout);
            system(buffer); 
        }
        close(sock);
    }
    return 0;
}
