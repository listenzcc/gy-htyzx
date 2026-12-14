#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_LINE 2048

// 去除首尾空白
static void trim(char *s)
{
    if (!s)
        return;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r' || s[len - 1] == ' ' || s[len - 1] == '\t'))
    {
        s[--len] = '\0';
    }
    char *p = s;
    while (*p == ' ' || *p == '\t')
        p++;
    if (p != s)
        memmove(s, p, strlen(p) + 1);
}

// 读取配置 (ANSI 读取)
static int read_config(const char *path, const char *key, char *out, size_t out_size)
{
    FILE *fp = fopen(path, "r");
    if (!fp)
        return -1;

    char line[MAX_LINE];
    int found = 0;
    size_t key_len = strlen(key);

    while (fgets(line, sizeof(line), fp))
    {
        trim(line);
        if (line[0] == '\0' || line[0] == '#')
            continue;
        if (strncmp(line, key, key_len) == 0)
        {
            char *p = line + key_len;
            while (*p == ' ' || *p == '\t')
                p++;
            if (*p == '=')
            {
                p++;
                while (*p == ' ' || *p == '\t')
                    p++;
                strncpy(out, p, out_size - 1);
                out[out_size - 1] = '\0';
                trim(out);
                // 替换正斜杠
                for (size_t i = 0; i < strlen(out); i++)
                {
                    if (out[i] == '/')
                        out[i] = '\\';
                }
                // 去除双引号
                if (out[0] == '"' && strlen(out) >= 2 && out[strlen(out) - 1] == '"')
                {
                    memmove(out, out + 1, strlen(out) - 2);
                    out[strlen(out) - 2] = '\0';
                }
                found = 1;
                break;
            }
        }
    }
    fclose(fp);
    return found ? 0 : -1;
}

int main(int argc, char *argv[])
{
    char exe_dir[MAX_PATH];
    GetModuleFileNameA(NULL, exe_dir, MAX_PATH);
    char *slash = strrchr(exe_dir, '\\');
    if (slash)
        *slash = '\0';

    char config_path[MAX_PATH];
    // snprintf(config_path, sizeof(config_path), "%s\\config.txt", exe_dir);
    snprintf(config_path, sizeof(config_path), "config.txt");

    char proj_dir[MAX_PATH] = {0};
    char python_exe[MAX_PATH] = {0};

    if (read_config(config_path, "project_dir", proj_dir, sizeof(proj_dir)) != 0 || proj_dir[0] == '\0')
    {
        MessageBoxA(NULL, "config.txt 中缺少 project_dir 或文件不存在", "错误", MB_ICONERROR);
        return 1;
    }
    if (read_config(config_path, "python_exe", python_exe, sizeof(python_exe)) != 0 || python_exe[0] == '\0')
    {
        MessageBoxA(NULL, "config.txt 中缺少 python_exe 或文件不存在", "错误", MB_ICONERROR);
        return 1;
    }

    if (GetFileAttributesA(proj_dir) == INVALID_FILE_ATTRIBUTES)
    {
        char msg[MAX_PATH + 256];
        snprintf(msg, sizeof(msg), "工程目录不存在！\n\n程序实际读取到的路径是：\n[%s]", proj_dir);
        MessageBoxA(NULL, msg, "错误", MB_ICONERROR);
        return 1;
    }
    if (GetFileAttributesA(python_exe) == INVALID_FILE_ATTRIBUTES)
    {
        char msg[MAX_PATH + 256];
        snprintf(msg, sizeof(msg), "Python解释器不存在！\n\n程序实际读取到的路径是：\n[%s]", python_exe);
        MessageBoxA(NULL, msg, "错误", MB_ICONERROR);
        return 1;
    }

    char py_dir[MAX_PATH];
    strncpy(py_dir, python_exe, sizeof(py_dir) - 1);
    py_dir[sizeof(py_dir) - 1] = '\0';
    char *last = strrchr(py_dir, '\\');
    if (last)
        *last = '\0';

    // 构造 cmd 命令行
    // /k 保持窗口打开；执行完 main.py 后 pause 等待按键（和你的 bat 一样）
    char cmdline[4096];
    snprintf(cmdline, sizeof(cmdline),
             "cmd.exe /k \"set \"PATH=%s;%%PATH%%\" && cd /d \"%s\" && echo [launcher] 正在启动 main.py... && python ./python/main.py & pause\"",
             py_dir, proj_dir);

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    if (!CreateProcessA(NULL, cmdline, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
    {
        char msg[512];
        snprintf(msg, sizeof(msg), "启动 cmd 失败，错误码 %lu", GetLastError());
        MessageBoxA(NULL, msg, "错误", MB_ICONERROR);
        return 1;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return 0;
}