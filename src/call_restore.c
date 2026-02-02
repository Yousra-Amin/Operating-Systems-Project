#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

int
main(int argc, char *argv[])
{

  printf(1, "started restore\n");

  restore("test_file.bin");

  printf(1, "finished restore\n");  // Should never see this as restore() starts from the saved program

  exit();
}
