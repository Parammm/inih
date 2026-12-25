/* Example: parse a simple configuration file */

#include <stdio.h>   // printf(), 标准输入输出
#include <stdlib.h>  // atoi(), 字符串转整数
#include <string.h>  // strcmp(), 字符串比较
#include "../ini.h"  // inih 库的 API 声明

typedef struct  // struct: 将不同类型的数据组织成一个整体
{
    int version;
    // 结构体内部并没有存储 Bob Smith 和 bob@smith.com 这两个字符串本身，而是存储它们的地址
    const char* name;  // const: 限制通过指针修改所指向的数据
    const char* email;
} configuration;

static int handler(void* user, const char* section, const char* name,
                   const char* value)
{
    configuration* pconfig = (configuration*)user;

    #define MATCH(s, n) strcmp(section, s) == 0 && strcmp(name, n) == 0
    if (MATCH("protocol", "version")) {
        pconfig->version = atoi(value);
    } else if (MATCH("user", "name")) {
        pconfig->name = strdup(value);
    } else if (MATCH("user", "email")) {
        pconfig->email = strdup(value);
    } else {
        return 0;  /* unknown section/name, error */
    }
    return 1;
}

int main(int argc, char* argv[])
{
    configuration config;

    printf("sizeof(int) = %zu\n", sizeof(int));
    printf("sizeof(char*) = %zu\n", sizeof(char*));
    printf("sizeof(configuration) = %zu\n", sizeof(configuration));

    config.version = 0;  /* set defaults */
    config.name = NULL;
    config.email = NULL;

    // 传入函数指针 handler，ini_parse() 会在解析到每个 name=value 对时调用它
    if (ini_parse("test.ini", handler, &config) < 0) {
        printf("Can't load 'test.ini'\n");
        return 1;
    }
    printf("Config loaded from 'test.ini': version=%d, name=%s, email=%s\n",
        config.version, config.name, config.email);

    if (config.name)
        free((void*)config.name);
    if (config.email)
        free((void*)config.email);

    return 0;
}
