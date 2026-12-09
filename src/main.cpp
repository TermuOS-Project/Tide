#include <stdio.h>
#include <string.h>
#include <stddef.h>

extern "C" {
#include <unistd.h>
}

static int read_line(char *buf, int cap)
{
    if (cap < 2)
        return -1;

    int n = 0;
    while (n < cap - 1) {
        char c;
        long r = read(0, &c, 1);
        if (r <= 0)
            break;
        if (c == '\r')
            continue;
        if (c == '\n')
            break;
        if (c == 0x7f || c == '\b') {
            if (n > 0) {
                --n;
                write(1, "\b \b", 3);
            }
            continue;
        }
        buf[n++] = c;
        write(1, &c, 1);
    }
    buf[n] = '\0';
    write(1, "\n", 1);
    return n;
}

static int split(char *line, char **argv, int max)
{
    int argc = 0;
    char *p = line;
    while (*p && argc < max) {
        while (*p == ' ' || *p == '\t')
            ++p;
        if (!*p)
            break;
        argv[argc++] = p;
        while (*p && *p != ' ' && *p != '\t')
            ++p;
        if (*p)
            *p++ = '\0';
    }
    return argc;
}

static void build_path(char *out, size_t cap, const char *cmd)
{
    if (cmd[0] == '/') {
        /* manual copy — avoid depending on snprintf */
        size_t i = 0;
        while (cmd[i] && i + 1 < cap) {
            out[i] = cmd[i];
            ++i;
        }
        out[i] = '\0';
        return;
    }

    const char *pre = "/bin/";
    const char *suf = ".tsys";
    size_t i = 0;
    for (size_t j = 0; pre[j] && i + 1 < cap; j++)
        out[i++] = pre[j];
    for (size_t j = 0; cmd[j] && i + 1 < cap; j++)
        out[i++] = cmd[j];
    for (size_t j = 0; suf[j] && i + 1 < cap; j++)
        out[i++] = suf[j];
    out[i] = '\0';
}

extern "C" int main(void)
{
    char line[256];
    char *argv[16];
    char path[128];

    printf("Tide - TermuOS shell\n");

    for (;;) {
        printf("tide# ");
        int n = read_line(line, (int)sizeof line);
        if (n < 0)
            break;
        if (n == 0)
            continue;

        int argc = split(line, argv, 16);
        if (argc == 0)
            continue;

        if (strcmp(argv[0], "exit") == 0)
            return 0;

        if (strcmp(argv[0], "help") == 0) {
            printf("builtins: exit help\n");
            printf("other: runs /bin/<name>.tsys\n");
            continue;
        }

        build_path(path, sizeof path, argv[0]);

        argv[0] = path;

        long pid = spawnv(path, argv);
        if (pid < 0) {
            printf("tide: not found: %s\n", path);
            continue;
        }
        waitpid(pid);
    }

    return 0;
}
