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

  
    key_pid = 5670;
    key_id  = 5671;
    key_str = 5681;

  
    if( (shmid_pid = shmget(key_pid, sizeof(int), 0666)) < 0 )   {
  
        perror("shmget pid");
        exit(1);
    }

    if( (shmid_id = shmget(key_id, sizeof(char), 0666)) < 0 )  {
   
        perror("shmget id");
        exit(1);
    }

    if( (shmid_str = shmget(key_str, BUFFERSIZE_NUMBER, 0666)) < 0 ) {
   
        perror("shmget str");
        exit(1);
    }

 
    if( (shm_pid = (int *)shmat(shmid_pid, NULL, 0)) == (int *) -1 )  {
 
        perror("shmat pid");
        exit(1);
    }

    if( (shm_id = (char *)shmat(shmid_id, NULL, 0)) == (char *) -1 )     {

        perror("shmat id");
        exit(1);
    }

    if( (shm_str = (char *)shmat(shmid_str, NULL, 0)) == (char *) -1 )   {
  
        perror("shmat str");
        exit(1);
    }


    while( *shm_id != 'B' )
        usleep(10000);

  
    *shm_pid = (int)getpid();
    snprintf(shm_str, BUFFERSIZE_NUMBER, "I am Process C");

   
    usleep(80000);


    *shm_id = 'C';

 
    shmdt(shm_pid);
    shmdt(shm_id);
    shmdt(shm_str);

    return 0;
}
