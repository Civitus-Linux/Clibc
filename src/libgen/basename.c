#include <libgen.h>
#include <string.h>

char*
basename(char *path) {
    char *p;
    if(!path || !*path) {
        return (char *)".";
    }
    p = path + strlen(path);
    while(p > path && p[-1] == '/') {
        --p;
    }
    if(p == path) {
        path[1] = '\0';
        return path;
    }
    *p = '\0';
    while(p > path && p[-1] != '/') {
        --p;
     }

    return p;
}
