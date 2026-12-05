#include "kernel/pstat.h"
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main()
{
    struct pstat ps;
    int count = 30;
    int interval = 300;

for (int i = 0; i < count; i++){
    getpinfo(&ps);
    printf("snapshot number: %d uptime: %d\n", i, uptime());
    for(int j = 0; j<NPROC; j++){
	if (ps.inuse[j])
        printf("pid: %d, runtime: %d, pass: %d\n", ps.pid[j], ps.runtime[j], ps.pass[j]);
    }
    printf("passtotal = %d\n", ps.passTotal);
    pause(interval);

}

    exit(0);
}
