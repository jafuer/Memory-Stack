#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/mman.h>
#include<unistd.h>
#include <limits.h>
#include <signal.h>
#include <malloc.h>
#include<string.h>

#define handle_error(msg) do {perror(msg); exit(EXIT_FAILURE);} while(0)

static char *buffer;

/* 
Note: calling printf() from a signal handler is not safe
(and should not be done in production programs), since
printf() is not async-signal-safe; see signal-safety(7).
Nevertheless, we use printf() here as a simple way of
showing that the handler was called. 
*/
static void handler(int sig, siginfo_t *si, void *unused){
  printf("Got SIGSEGV at address: 0x%lx\n", (long) si->si_addr);
  exit(EXIT_FAILURE);
}
  
int main(int argc, char *argv[]){
  char *p, *buffer; // * means 'a pointer to'
	char c; //c is a char
  int pagesize;
	int i = 0, size;
  
  struct sigaction sa;
  sa.sa_flags = SA_SIGINFO;
  sigemptyset(&sa.sa_mask);
  sa.sa_sigaction = handler;
  
  if(sigaction(SIGSEGV, &sa, NULL) == -1)
    handle_error("sigaction");

  // Initializing Pagesize, most systems its 4096 bytes
  pagesize = sysconf(_SC_PAGE_SIZE);
  
  if(pagesize == -1)
    handle_error("sysconf");
 
  //Allocate a buffer; it will have the default protection of PROT_READ|PROT_WRITE. 
  size = pagesize * 10;
  p = memalign(pagesize, size); //Allocating buffer of size of ten pages
  
  if (p == NULL)
    handle_error("memalign");

  memset(p, 0x00, size); // Zeros
  memset(p, 0x41, size); // 'A'
  
  for(i = 0; i < 10; i++){
    /*
    Printing all pages first bytes from first page. 
    The usage of %d format specifier causes compilation warnings.
    */	
	  printf("Address of %d Page: %p\n", i + 1, (void *)(p + (i * pagesize)));
  }

  // TODO: Start writing code here and can define variables for functions above

	char *name = "James";
	int n = strlen(name);
	char *page9 = p + (8 * pagesize);
	char *page10 = p + (9 * pagesize);
	memcpy(page9, name, n);
	memcpy(page10, name, n);
	printf("%.*s\n", n, page9);
	printf("%.*s\n", n, page10);
	char *lname = "Fuerlinger";
	int h = strlen(lname);
	char *page7 = p + (6 * pagesize);
	char *page8 = p + (7 * pagesize);
	if (mprotect(page7, 2 * pagesize, PROT_READ | PROT_WRITE) == -1) {
 	   perror("mprotect");
    	   exit(EXIT_FAILURE);
}
	memcpy(page7, lname, h);
	memcpy(page8, lname, h);
	printf("%.*s\n", h, page7);
	printf("%.*s\n", h, page8);
	char *username = "jaf34";
	int g = strlen(username);
	char *page5 = p + (4 * pagesize);
	char *page6 = p + (5 * pagesize);
	if (mprotect(page5, 2 * pagesize, PROT_WRITE) == -1) {
	    perror("mprotect");
	    exit(EXIT_FAILURE);
}
	memcpy(page5, username, g);
	memcpy(page6, username, g);
	printf("%.*s\n", g, page5);
	printf("%.*s\n", g, page6);
char *spot = memalign(pagesize, 2 * pagesize);
if (spot == NULL) {
    perror("memalign");
    exit(EXIT_FAILURE);
}
page7 = p + (6 * pagesize);
page8 = p + (7 * pagesize);

memcpy(spot, page7, pagesize);
memcpy(spot + pagesize, page8, pagesize);
char *dest = memalign(pagesize, 2 * pagesize);
page6 = p + (5 * pagesize);
page9 = p + (8 * pagesize);

memcpy(dest, page6, pagesize);
memcpy(dest + pagesize, page9, pagesize);
mprotect(page6, pagesize, PROT_NONE);
memcpy(dest, page6, pagesize);
	  exit(EXIT_SUCCESS);
}
