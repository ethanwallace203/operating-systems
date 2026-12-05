#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"
#include "pstat.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_getpinfo(void)
{
  uint64 userAddress;
  struct pstat ps;

  argaddr(0, &userAddress);
  if(userAddress == 0){
    return -1;
  } 
  sendpinfo(&ps);
  pagetable_t table = myproc()->pagetable;
  uint64 pstatSize = sizeof(struct pstat);
  uint64 addrSize = myproc()->sz;
  if(copyout(table, addrSize, userAddress, (char *)&ps, pstatSize) < 0){
    return -1;
  }
  return 0;
}

uint64
sys_setstride(void)
{
  int p;

  argint(0, &p);
  if(p < 1){
    return(-1);
  }
  myproc()->stride = p;
  return(0);
}

uint64
sys_pgaccess(void)
{
  uint64 start;
  int pageNum;
  uint64 userAdd;
  int mask = 0;
  argaddr(0, &start);
  argint(1, &pageNum);
  argaddr(2, &userAdd);
  if((pageNum > 32) || (pageNum < 0)) {
    return -1;
  }
  if (pgaccess(myproc()->pagetable, start, pageNum, &mask) < 0) {
    return -1;
  }
  if (copyout(myproc()->pagetable, myproc()->sz, userAdd, (char *)&mask, sizeof(mask)) < 0) {
    return -1;
  }
  return 0;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

uint64
sys_getfilenum(void) 
{
  int pid;
  argint(0, &pid);
  return getfilenum(pid);
}
// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
