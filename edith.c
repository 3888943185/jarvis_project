#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>

#define EDITH_MAX_INPUT 100
#define FIFO_PATH "/data/data/com.termux/files/home/jarvis_edith.fifo"
#define ANS_FILE "/data/data/com.termux/files/home/edith_answer.txt"

void show(const char *line) {
    printf("Edith: %s\n", line);
}

/* 旧通道：守 FIFO，接收并显示 Jarvis 发来的话 */
void fifo_recv(void) {
    char buf[256];
    int fd = open(FIFO_PATH, O_RDONLY);
    if (fd < 0) return;
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n > 0) {
        buf[n] = 0;
        printf("[来自 Jarvis] %s\n", buf);
    }
    close(fd);
}

/* 临时借一次本地模型回答（用完即退，不常驻） */
void ask_model(const char *q) {
    char cmd[1000];
    snprintf(cmd, sizeof(cmd),
        "/data/data/com.termux/files/home/llama.cpp/build/bin/llama-cli "
        "-m /data/data/com.termux/files/home/models/Qwen2.5-0.5B-Instruct-Q4_K_M.gguf "
        "-c 512 --single-turn -p \"%s\" -o %s 2>/dev/null", q, ANS_FILE);
    system(cmd);
    FILE *af = fopen(ANS_FILE, "r");
    if (!af) { show("读取回答失败"); return; }
    char line[256];
    while (fgets(line, sizeof(line), af)) {
        line[strcspn(line, "\n")] = 0;
        if (!strcmp(line, "User:") || !strcmp(line, "Assistant:")) continue;
        if (strlen(line) == 0) continue;
        show(line);
    }
    fclose(af);
}

int main() {
    pid_t pid = fork();
    if (pid == 0) {
        /* 子进程：持续守 FIFO 接收通道 */
        while (1) { fifo_recv(); sleep(1); }
    }

    show("EDITH ONLINE. 辅助系统就绪，等待指令。");
    char input[EDITH_MAX_INPUT];
    while (1) {
        printf("Edith> ");
        if (fgets(input, EDITH_MAX_INPUT, stdin) == NULL) break;
        input[strcspn(input, "\n")] = 0;
        if (!strcmp(input, "exit") || !strcmp(input, "quit")) {
            show("Edith 已下线。");
            break;
        }
        if (strlen(input) > 0) ask_model(input);
    }
    kill(pid, SIGTERM);
    return 0;
}
