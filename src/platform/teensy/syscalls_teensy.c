// -------------------- SYSTEM CALLS --------------------
int _open(const char *path, int flags, int mode) {
      return -1;
}

int _close(int fd) {
    return -1;
}

int _read(int fd, char *ptr, int len) {
    return -1;
}

int _write(int fd, char *ptr, int len) {
    return -1;
}

int _lseek(int fd, int ptr, int dir) {
    return -1;
}

int _link(const char *oldpath, const char *newpath) {
  return -1;
}

int _unlink(const char *path) {
    return -1;
}

/*int _fstat(int fd, struct stat *st) {
    return -1;
}*/

int _isatty(int fd) {
  return -1;
}

int _getpid(void) {
  return 1;
}

int _kill(int pid, int sig) {
  return -1;
}

int _times(void *buffer) {
  return -1;
}