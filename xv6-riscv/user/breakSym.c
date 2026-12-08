/*
symlink tester
*/
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void
writefile(char *name, char *contents)
{
  int fd = open(name, O_CREATE | O_WRONLY);
  if (fd < 0) {
    printf("FAILED: create %s\n", name);
    exit(1);
  }
  write(fd, contents, strlen(contents));
  close(fd);
}

void
main(void)
{
  char buffer[10];
  printf("test_long_chain: A->B->C->D->E->F->G->H->I->J->K->target ");
  unlink("target");
  unlink("A");
  unlink("B");
  unlink("C");
  unlink("D");
  unlink("E");
  unlink("F");
  unlink("G");
  unlink("H");
  unlink("I");
  unlink("J");
  unlink("K");
  writefile("target", "x");
  symlink("B", "A");
  symlink("C", "B");
  symlink("D", "C");
  symlink("E", "D");
  symlink("F", "E");
  symlink("G", "F");
  symlink("H", "G");
  symlink("I", "H");
  symlink("J", "I");
  symlink("K", "J");
  symlink("target", "K");
  int fd = open("A", 0);
  if (fd < 0) {
    printf("FAIL\n");
    exit(1);
  }
  if (read(fd, buffer, sizeof(buffer)) != 1) {
    printf("FAIL (file contents not correct)\n");
    exit(1);
  }
  if (buffer[0] != 'x') {
    printf("FAIL (file contents not correct)\n");
    exit(1);
  }
  close(fd);
  printf("PASS\n");
}