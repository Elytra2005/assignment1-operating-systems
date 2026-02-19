#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFERSIZE_NUMBER  512

int main()
{

    int shmid_pid;
    int shmid_id;
    int shmid_str;

    key_t key_pid;
    key_t key_id;
    key_t key_str;

    int  *shm_pid;
    char *shm_id;
    char *shm_str;

    key_pid = 5670;
    key_id  = 5671;
    key_str = 5681;

    if( (shmid_pid = shmget(key_pid, sizeof(int), IPC_CREAT | 0666)) < 0 ){
        perror("shmget pid");
        exit(1);
    }

    if( (shmid_id = shmget(key_id, sizeof(char), IPC_CREAT | 0666)) < 0 ){
        perror("shmget id");
        exit(1);
    }

    if( (shmid_str = shmget(key_str, BUFFERSIZE_NUMBER, IPC_CREAT | 0666)) < 0 ){
        perror("shmget str");
        exit(1);
    }

    if( (shm_pid = (int *)shmat(shmid_pid, NULL, 0)) == (int *) -1 ){
        perror("shmat pid");
        exit(1);
    }

    if( (shm_id = (char *)shmat(shmid_id, NULL, 0)) == (char *) -1 ){
        perror("shmat id");
        exit(1);
    }

    if( (shm_str = (char *)shmat(shmid_str, NULL, 0)) == (char *) -1 ){
        perror("shmat str");
        exit(1);
    }

    pid_t pidB = fork();

    if(pidB == 0){

        pid_t pidC = fork();

        if(pidC == 0){
            while( *shm_id != 'B' )
                usleep(10000);

            *shm_pid = (int)getpid();
            snprintf(shm_str, BUFFERSIZE_NUMBER, "I am Process C");
            usleep(80000);
            *shm_id = 'C';

            exit(0);
        }

        while( *shm_id != 'A' )
            usleep(10000);

        *shm_pid = (int)getpid();
        snprintf(shm_str, BUFFERSIZE_NUMBER, "I am Process B");
        usleep(80000);
        *shm_id = 'B';

        wait(NULL);
        exit(0);
    }

    // process a 

    *shm_pid = (int)getpid();
    *shm_id  = 'A';

    snprintf(shm_str, BUFFERSIZE_NUMBER, "I am Process A");
    printf("%s - %d\n", shm_str, *shm_pid);

    while( *shm_id != 'B' )
        usleep(10000);

    printf("%s - %d\n", shm_str, *shm_pid);

    while( *shm_id != 'C' )
        usleep(10000);

    printf("%s - %d\n", shm_str, *shm_pid);

    printf("GoodBye %d\n", (int)getpid());

    wait(NULL);

    shmdt(shm_pid);
    shmdt(shm_id);
    shmdt(shm_str);

    shmctl(shmid_pid, IPC_RMID, NULL);
    shmctl(shmid_id,  IPC_RMID, NULL);
    shmctl(shmid_str, IPC_RMID, NULL);

    return 0;
}
