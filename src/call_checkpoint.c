#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

int
main(int argc, char *argv[])
{

  printf(1, "A\n");
  
  int ret = checkpoint("test_file.bin");
  if (ret != 0) {
    printf(1, "Checkpoint returned with error: %d\n", ret);
  }

  printf(1, "B\n");
  printf(1, "C\n");

  exit();
}
