#include <libgen.h>

char*
dirname(char *path) {
    char* end;
    char* dir;

    if(!path || !*path) {
        return (char *)".";
    }
    for(end = path; *end; ++end);
    while(end > path + 1 && end[-1] == '/') {
        --end;
    }
    dir = end;
    while(dir > path && dir[-1] != '/') {
        --dir;
    }
    while(dir > path && dir[-1] == '/') {
        --dir;
    }
    if(dir == path) {
        if(*path != '/') {
            return (char *)".";
        }
        path[1] = '\0';
        return path;
    }

    *dir = '\0';
    return path;
}
