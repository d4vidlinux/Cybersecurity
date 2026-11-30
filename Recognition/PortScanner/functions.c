#include "functions.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <getopt.h>
#include <pthread.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/select.h>


static char *help = "Usage: ./main <IP> [options]\n\nBasic options:\n\n-h\thelp screen\n-p\tspecifies a port to scan\n-s\tconfigure a start port. (Default: 0)\n-l\tconfigue a limit port. (Default: 65535)\n-t\tSet the number of concurrent threads. (Default: 10)\n-T\tSet timeout in seconds. (Default: 5)\n\n";

char *target_ip;
int port = 0;
int limit = 65535;
int num_threads = 10;
int timeout_sec = 5;
pthread_t *t;
pthread_mutex_t mutex;


void *ThreadFunc(void *arg){

    int current_port;

    while(1){

        pthread_mutex_lock(&mutex);
        if (port > limit){
            pthread_mutex_unlock(&mutex);
            break;
        }

        current_port = port;
        port++;
        pthread_mutex_unlock(&mutex);

        Connection(target_ip, current_port);
    }

    return NULL;
}



void print_help(void){
    printf("%s", help);
}

int Connection(char *ip, int port){
 
    int sockfd;

    struct sockaddr_in target;
    struct servent *service;

    if(port < 0 || port > limit) return -1;


    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) return -1;


    memset(&target, 0, sizeof(target));
    
    target.sin_family = AF_INET;
    target.sin_port = htons(port);

    inet_pton(AF_INET, ip, &target.sin_addr);

    // Flags for NONBLOCK
    int flags = fcntl(sockfd, F_GETFL, 0);
    fcntl(sockfd, F_SETFL, flags | O_NONBLOCK);

    // Connection
    int try_connect = connect(sockfd, (struct sockaddr *)&target, sizeof(target));

    if ( try_connect < 0 && errno != EINPROGRESS) {
        close(sockfd);
        return -1;
    }

    else if ( try_connect == 0 ){

        pthread_mutex_lock(&mutex);

        service = getservbyport(htons(port), "tcp");

        if (service != NULL) {
            printf("Port Opened: %d\t", port);
            printf("Service: %s - Protocol: %s\n", service->s_name, service->s_proto);
        } else {
            printf("Port Opened: %d\t", port);
            printf("Service: Unknown - Protocol: tcp\n");
        }
        pthread_mutex_unlock(&mutex);

        close(sockfd);
        return 0;
    }

    else {

        int response;

        fd_set wfds;
        FD_ZERO(&wfds);
        FD_SET(sockfd, &wfds);

        struct timeval tv;
        tv.tv_sec = timeout_sec;
        tv.tv_usec = 0;


        response = select(sockfd + 1, NULL, &wfds, NULL, &tv);

        if (response == 0) {

            errno = ETIMEDOUT;
            
            pthread_mutex_lock(&mutex);

            service = getservbyport(htons(port), "tcp");

            if (service != NULL){

                printf("Port Filtered: %d\t", port);
                printf("Service: %s - Protocol: %s\n", service->s_name, service->s_proto);

            }

            else {

                printf("Port Filtered: %d\t", port);
                printf("Service: Unknown - Protocol: tcp\n");

            }

            pthread_mutex_unlock(&mutex);

            close(sockfd);
            return 1;

        } else if (response < 0) {

            perror("Select error");
            close(sockfd);
            return -1;
        }

        int so_error;
        socklen_t len = sizeof(so_error);
        getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &len);
        if (so_error == 0){
            errno = so_error;

            pthread_mutex_lock(&mutex);

            service = getservbyport(htons(port), "tcp");

            if (service != NULL) {
                printf("Port Opened: %d\t", port);
                printf("Service: %s - Protocol: %s\n", service->s_name, service->s_proto);
            } else {
                printf("Port Opened: %d\t", port);
                printf("Service: Unknown - Protocol: tcp\n");
            }

            pthread_mutex_unlock(&mutex);

            close(sockfd);
            return 0;
        }

        fcntl(sockfd, F_SETFL, flags);
        close(sockfd);
        return -1;
    }
    
    
}


void PortScan(int argc, char **argv, char *ip){

    int opt;
    target_ip = ip;

    pthread_mutex_init(&mutex, NULL);
    while ((opt = getopt(argc, argv, "p:hs:l:t:T:")) != -1){
    
        switch (opt){

            case 'h':
                printf("%s", help);
                exit(0);

        
            case 'p': {
                port = atoi(optarg);
                int status = Connection(ip, port);
                if (status < 0){
                    printf("Port Closed: %d\n", port);
                    exit(0);
                }
                pthread_mutex_destroy(&mutex);
                exit(0);
            }
            case 's':
                port = atoi(optarg);
                break;
            
            
            case 'l':
                limit = atoi(optarg);
                break;
            
            case 't':
                num_threads = atoi(optarg);
                if (num_threads <= 0) num_threads = 1;
                break;

            case 'T':
                timeout_sec = atoi(optarg);
                if (timeout_sec < 0) timeout_sec = 0;
                break;

            default:
                break;
        }

    }
    
    t = malloc(sizeof(pthread_t) * num_threads);
    if (t == NULL){
        perror("Error allocating threads!\n");
        exit(1);
    }


    for (int i = 0; i < num_threads; i++){
        pthread_create(&t[i], NULL, ThreadFunc, NULL);
    }
    for (int i = 0; i < num_threads; i++){
        pthread_join(t[i], NULL);
    }
    pthread_mutex_destroy(&mutex);
    free(t);
}
