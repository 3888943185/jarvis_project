#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define USE_TCP 0   // 板子到货后改成1
#define FIFO_PATH "./jarvis_edith.fifo"
#define TCP_IP "192.168.4.1"  // ESP8266默认IP
#define TCP_PORT 8888

int tcp_send(const char *msg)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock < 0) return -1;
    struct sockaddr_in serv;
    serv.sin_family = AF_INET;
    serv.sin_port = htons(TCP_PORT);
    inet_pton(AF_INET, TCP_IP, &serv.sin_addr);
    if(connect(sock,(struct sockaddr*)&serv,sizeof(serv)) < 0){
        close(sock);
        return -1;
    }
    send(sock, msg, strlen(msg), 0);
    close(sock);
    return 0;
}

int fifo_send(const char *msg)
{
    int fd = open(FIFO_PATH, O_WRONLY);
    if(fd < 0) return -1;
    write(fd, msg, strlen(msg));
    close(fd);
    return 0;
}

int main()
{
    char buf[256];
    while(1)
    {
        FILE *fp = fopen("sandbox_state.txt","r");
        if(fp)
        {
            fgets(buf, sizeof(buf), fp);
            fclose(fp);
            size_t len = strlen(buf);
            if(len>0 && buf[len-1]=='\n') buf[len-1] = 0;

#if USE_TCP
            tcp_send(buf);
#else
            fifo_send(buf);
#endif
            printf("Jarvis send: %s\n", buf);
        }
        sleep(2);
    }
    return 0;
}


