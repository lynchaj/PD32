#include <stdio.h>
#include <ctype.h>

main(argc,argv)
int argc;
char **argv;
{
    int fi,open(),len,*ptr,*index(),newbase;
    char *buf,*malloc(),temp[128],fname[128];

    if (argc < 3)
	strcpy(fname,"unix.exe");
    else
	strcpy(fname,argv[2]);
    
    if ((buf = malloc(30000)) == NULL) {
	fprintf(stderr,"CHPORT: Not enough memory to run\7\n");
	exit(1);
    }
    
    if ((fi = open(fname,0)) < 0) {
	fprintf(stderr,"CHPORT: Can't find UNIX.EXE!");
	exit(1);
    }
    
    if ((len = read(fi,buf,30000)) < 1) {
	fprintf(stderr,"CHPORT: Can't read UNIX.EXE!");
	exit(1);
    }
    close(fi);
    
    if ((ptr = index(buf,"Default port values follow -->",len)) == NULL) {
	fprintf(stderr,"CHPORT: Can't find values to modify!\7");
	exit(1);
    }

    printf("Current base port value (hex) = %x\n", *ptr);

    if (argc > 1) {
	sscanf(argv[1],"%x",&newbase);
    } else {
	printf("Please enter new base port value (hex)? ");
	gets(temp);
	sscanf(temp,"%x",&newbase);
    }
    if (newbase < 0x100 || newbase > 0x400) {
	fprintf(stderr,"CHPORT: Base port (%x) out of range.\n",newbase);
	exit(1);
    }
    
    *ptr++ = newbase;
    *ptr++ = newbase + 2;
    *ptr++ = newbase + 4;
    *ptr++ = newbase + 6;
    
    if ((fi = open(fname,1)) < 0) {
	fprintf(stderr,"CHPORT: Can't find UNIX.EXE!");
	exit(1);
    }
    
    if (len != write(fi,buf,len)) {
	fprintf(stderr,"CHPORT: Can't write UNIX.EXE!");
	exit(1);
    }
    close(fi);
    
}

int *index(mem,str,cnt)
char *mem,*str;
int cnt;
{
    register char *t;
    
    for (;cnt >0; cnt--) {
	t = str;
	while (*mem == *t && *t)  {
	    mem++;
	    cnt--;
	    t++;
	}
	if (*t == '\0')
return((int *)mem);
	mem++;
    }
    return((int *)0);
}

	
    
    
    
