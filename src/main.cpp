#include <reproc/run.h>

int main(void) {
    const char* args[] = {"echo", "Hello, world!", NULL};
    return reproc_run(args, (reproc_options){0});
}
