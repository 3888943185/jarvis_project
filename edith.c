#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define USE_TCP 0
#define FIFO_PATH "./jarvis_edith.fifo"
#define LISTEN_PORT 8888

void fifo_recv()
{
    char buf[256];
    int fd = open(FIFO_PATH, O_RDONLY);
    if(fd < 0) return;
    read(fd, buf, sizeof(buf));
    printf("Edith recv: %s\n", buf);
    close(fd);
}

void tcp_server()
{
    int server = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(LISTEN_PORT);
    addr.sin_addr.s_addr = INADDR_ANY;
    bind(server,(struct sockaddr*)&addr,sizeof(addr));
    listen(server,1);
    char buf[256]={0};
    int c = accept(server,NULL,NULL);
    read(c,buf,sizeof(buf));
    printf("Edith TCP recv: %s\n", buf);
    close(c);
    close(server);
}

int main()
{
    while(1)
    {
#if USE_TCP
        tcp_server();
#else
        fifo_recv();
#endif
        sleep(1);
    }
    return 0;
}



