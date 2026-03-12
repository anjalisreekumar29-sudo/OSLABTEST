#include <stdio.h>
#include <pthread.h>

pthread_mutex_t lock;

void* even()
{
    for(int i=2;i<=40;i+=2)
    {
        pthread_mutex_lock(&lock);
        printf("Even: %d\n",i);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void* odd()
{
    for(int i=1;i<=39;i+=2)
    {
        pthread_mutex_lock(&lock);
        printf("Odd: %d\n",i);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main()
{
    pthread_t t1,t2;

    pthread_mutex_init(&lock,NULL);

    pthread_create(&t1,NULL,even,NULL);
    pthread_create(&t2,NULL,odd,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    pthread_mutex_destroy(&lock);

    return 0;
}
