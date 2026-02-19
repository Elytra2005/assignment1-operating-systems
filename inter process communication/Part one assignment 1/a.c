#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h> /* for exit */
#include <unistd.h> /* for getpid, usleep */

#define BUFFERSIZE_NUMBER  512

int
main()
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

 
    // my shared mem keys one for storing the pid, (ii) for storing the process identifier (A, B or C) and (iii) for storing the string
    key_pid = 5670;
    key_id  = 5671;
    key_str = 5681;

    // making segs
    if( (shmid_pid = shmget(key_pid, sizeof(int), IPC_CREAT | 0666)) < 0 )   {
  
        perror("shmget pid");
        exit(1);
    }

    if( (shmid_id = shmget(key_id, sizeof(char), IPC_CREAT | 0666)) < 0 )    {
 
        perror("shmget id");
        exit(1);
    }

    if( (shmid_str = shmget(key_str, BUFFERSIZE_NUMBER, IPC_CREAT | 0666)) < 0 )  {

        perror("shmget str");
        exit(1);
    }

    // attach segs to shared mem
    if( (shm_pid = (int *)shmat(shmid_pid, NULL, 0)) == (int *) -1 )  {
        perror("shmat pid");
        exit(1);
    }

    if( (shm_id = (char *)shmat(shmid_id, NULL, 0)) == (char *) -1 )  {
        perror("shmat id");
        exit(1);
    }

    if( (shm_str = (char *)shmat(shmid_str, NULL, 0)) == (char *) -1 )   {
        perror("shmat str");
        exit(1);
    }

    // writes i am process A to shared mem, then asks for B and C to complete
    *shm_pid = (int)getpid();
    *shm_id  = 'A';

    snprintf(shm_str, BUFFERSIZE_NUMBER, "I am Process A");
    printf("%s - %d\n", shm_str, *shm_pid);

   // waits for B to write 'B' to shared mem, then prints B's info, then waits for C to write 'C' to shared mem, then prints C's info, then exits
    while( *shm_id != 'B' )
        usleep(10000);

    printf("%s - %d\n", shm_str, *shm_pid);

    while( *shm_id != 'C' )
        usleep(10000);

    printf("%s - %d\n", shm_str, *shm_pid);

    // good bye message :(
    printf("GoodBye %d\n", (int)getpid());

    // shmdetach to prevent issues hopefullg not
    shmdt(shm_pid);
    shmdt(shm_id);
    shmdt(shm_str);


    shmctl(shmid_pid, IPC_RMID, NULL);
    shmctl(shmid_id,  IPC_RMID, NULL);
    shmctl(shmid_str, IPC_RMID, NULL);

    return 0;
}
