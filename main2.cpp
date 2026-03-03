#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

// Using const char* to avoid literal-to-pointer conversion warnings
void takePic(const char* filename) {
    pid_t pid = fork();

    if (pid == -1) {
        // Fork failed
        perror("fork");
        return;
    }

    if (pid == 0) {
        // Child process
        execl("/usr/bin/raspistill",
              "raspistill",
              "-n",    // No preview
              "-vf",   // Vertical flip
              "-o",    // Output file
              filename,
              NULL);
        
        // If execl returns, it failed
        perror("execl");
        exit(1);
    } else {
        // Parent process: Wait for the camera to finish
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            std::cout << "Image saved to: " << filename << std::endl;
        } else {
            std::cerr << "Error: Camera process failed." << std::endl;
        }
    }
}

int main() {
    // Ensure this directory exists on your Pi!
    const char* path = "/home/pi/Desktop/image1.jpg";
    
    std::cout << "Capturing..." << std::endl;
    takePic(path);
    
    return 0;
}
