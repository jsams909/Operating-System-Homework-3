#include <iostream>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main() {
    const int SIZE = 20;
    int arr[SIZE];

    srand(time(0));
    cout << "Array elements: ";
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100 + 1;
        cout << arr[i] << " ";
    }
    cout << endl << endl;

    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        close(pipefd[0]); 

        int childMin = arr[10];
        for (int i = 11; i < SIZE; i++) {
            if (arr[i] < childMin)
                childMin = arr[i];
        }

        cout << "Child Process:" << endl;
        cout << "  PID        : " << getpid() << endl;
        cout << "  Second half: ";
        for (int i = 10; i < SIZE; i++) cout << arr[i] << " ";
        cout << endl;
        cout << "  Minimum    : " << childMin << endl << endl;

        write(pipefd[1], &childMin, sizeof(childMin));
        close(pipefd[1]);

    } else {
        close(pipefd[1]); 

        int parentMin = arr[0];
        for (int i = 1; i < SIZE / 2; i++) {
            if (arr[i] < parentMin)
                parentMin = arr[i];
        }

        int childMin;
        read(pipefd[0], &childMin, sizeof(childMin));
        close(pipefd[0]);

        wait(nullptr); 

        cout << "Parent Process:" << endl;
        cout << "  PID        : " << getpid() << endl;
        cout << "  First half : ";
        for (int i = 0; i < SIZE / 2; i++) cout << arr[i] << " ";
        cout << endl;
        cout << "  Minimum    : " << parentMin << endl << endl;

        int overallMin = (parentMin < childMin) ? parentMin : childMin;

       
        cout << "  Minimum of first half  (parent): " << parentMin  << endl;
        cout << "  Minimum of second half (child) : " << childMin   << endl;
        cout << "  Overall minimum of array       : " << overallMin << endl;
      
    }

    return 0;
}