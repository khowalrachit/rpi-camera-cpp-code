#include <signal.h>
#include <unistd.h>
#include <string>

static pid_t pid = 0;

void takePic (char* filename)
{
	if((pid = fork()) == 0)
	{
		execl("/usr/bin/rpicam-still", 
              "rpicam-still", 
              "-t", "1000", 
              "--nopreview", 
              "-o", filename, 
              NULL);
	}
}

