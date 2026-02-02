## File changes

### syscall.h
Defines the system call numbers

```
#define SYS_checkpoint 22 
#define SYS_restore    23
```



### syscall.c
Definitions for functions mentioned in sysproc.c

```
extern int sys_checkpoint(void);
extern int sys_restore(void);

[SYS_checkpoint]  sys_checkpoint,
[SYS_restore]     sys_restore,
```

### sysproc.c

```
// save a process's complete state (memory and CPU information) to a file
int
sys_checkpoint(void)
{
  return checkpoint();
}

// reload a process's saved state and continue execution
int
sys_restore(void)
{
  return restore();
}
```

### usys.S
Trap instruction to be invoked when system call is made.

```
SYSCALL(checkpoint)
SYSCALL(restore)
```



### defs.h
Definitions of actual system call functions, to be tied to proc.c

```
int             checkpoint(void);
int             restore(void);
```



### proc.c
Actual system call implementation

```
// save a process's complete state (memory and CPU information) to a file
int
checkpoint()
{
  cprintf("You just ran the checkpoint function!\n");
  return 22;
}

// reload that saved state and continue execution
int
restore()
{
  cprintf("You just ran the restore function!\n");
  return 23;
}
```


## ------------  Test files  ------------


### user.h
Definitions of system calls, to be used in user defined programs.

```
int checkpoint(void);
int restore(void);
```





### call_checkpoint.c
``` 
#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

int
main(int argc, char *argv[])
{
  checkpoint();

  exit();
}
```

### call_restore.c
```
#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

int
main(int argc, char *argv[])
{
  restore();

  exit();
}
```



## ---------- Steps -----------

1. System calls available to users in user.h

2. Users call system calls in their own programs (call_checkpoint.c).

3. usys.S has a special trap instruction which defines the system call that the
users can call

3. Special trap instruction mentioned in usys.S invoked that causes a jump 
to kernel code that handles the system call.

4. Jumps to sys_checkpoint() mentioned in sysproc.c, which calls the checkpoint()
function mentioned in proc.c



1. call_checkpoint.c -> user calls the system call
2. Trap function defined in usys.S causes a jump to sysproc.c
3. sysproc.c -> has a function sys_checkpoint which takes no params
4. We extract the filename parameter, and call the checkpoint(filename) defined in proc.c
5. checkpoint(filename) does the actual work of the system call
6. custom function kernel_file_open defined in sysfile.c called. 
    takes in filename and opens it. returns a file structure to be used.

Right now: only printing filename defined in the system call
Why?: Not sure whether to use another system call (write) or C file functions




checkpoint()

1. initializations of structures
2. Open the file - line 620
3. save the size, trapframe, 
4. initialize pagemap and number of pages
5. Loop to make the pagemap for user space pages
    5.1 find index of page
    5.2 find page table entry
    5.3 if page not initialized then continue
    5.4 if page unmapped or non-user (kernel) page the continue
    5.5 set the pagemap
6. write whole header to file
7. Loop to write page contents to file
    7.1. find page table entry
    7.2 check if page not initialized
    7.3 check if page unmapped or non-user pages
    7.4 find the page address from page table entry
    7.5. write page contents in page address to file
8. close the file
9. return



restore()

1. initializations of structures
2. open the file - line 712
3. read header
4. create new page table
5. loop to read pages from file
    5.1 find index
    5.2 check if page is user space or not (continue to next page in loop if kernel space)
    5.3. allocate physical memory
    5.4 read page contents
    5.5 map page into new page table
6. set current process page table and size
7. switch to use new page table
8. free old page table
9. reset the trap frame (confusing and probably the cause of the restore syscall crashing)
10. return
