
#include "types.h"
#include "defs.h"
#include "param.h"
#include "traps.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "fs.h"
#include "file.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "x86.h"
#include "stdarg.h"

//#include <string.h>


int drvmemread (struct inode *ip, char *dst, uxoff_t off, int n){
    if (ip->minor == 0){ // DEVNULL
        return 0;
    }
    else if (ip->minor == 1){
        memset(dst, 0, n);
        return n; 
    }
    else if (ip->minor ==2){
        void* off_v = P2V(off);
        if(off + n > PHYSTOP || off < EXTMEM){
            return -1;
        }
        memmove(dst,off_v,n);
        return n;
    }
    else if (ip->minor ==3){
        kmemread(dst,off,n);
    }
    return -1;
}

int drvmemwrite(struct inode *ip, char *buf, uxoff_t off, int n){
    if(ip->minor ==0 || ip->minor ==1){
        return n;
    }
    else if (ip->minor ==2){
        void* off_v = P2V(off);
        if(off + n> PHYSTOP || off < EXTMEM){
            return -1;
        }
        memmove(off_v,buf,n);
        return n;
    }
    else if (ip->minor ==3){
        kmemread(buf,off,n);
    }
    return -1;
}

void drvmeminit(void){
    devsw[DEVNULL].read= drvmemread;
    devsw[DEVNULL].write= drvmemwrite;
}