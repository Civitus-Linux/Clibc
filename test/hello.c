long write(int, const void*, unsigned long);
int main(void) {
    write(1, "Hello, from clibc!\n", 19);
    return 0;
}