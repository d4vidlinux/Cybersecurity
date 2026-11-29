#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <ifaddrs.h>
#include <net/ethernet.h>
#include <netdb.h>




struct sockaddr_in *addr;
struct ifaddrs *interfaces;

int sockfd, family, addrs, addrs_netmask;
char netmask[NI_MAXHOST];
char host[NI_MAXHOST];

int main(int argc, char **argv){

    if (getifaddrs(&interfaces) == -1){
        perror("getifaddrs");
        return 1;
    }


    for (struct ifaddrs *ifa = interfaces; ifa != NULL; ifa = ifa->ifa_next){
        
        if (ifa->ifa_addr == NULL) continue;

        family = ifa->ifa_addr->sa_family;
        

        if (family == AF_INET || family == AF_INET6){

            printf("%s --- %s\n", ifa->ifa_name, (family == AF_INET) ? "INET" : "INET6");


            addrs = getnameinfo(ifa->ifa_addr,
                         (family == AF_INET) ? sizeof(struct sockaddr_in) : sizeof(struct sockaddr_in6),
                         host, NI_MAXHOST,
                         NULL, 0, NI_NUMERICHOST);

            addrs_netmask = getnameinfo(ifa->ifa_netmask, (family == AF_INET) ? sizeof(struct sockaddr_in) : sizeof(struct sockaddr_in6), netmask, NI_MAXHOST, NULL, 0, NI_NUMERICHOST);

            if (addrs != 0 || addrs_netmask != 0){
                printf("getnameinfo() failed: %s\n", gai_strerror(addrs));
                return 1;
            }


            printf("\n\t\taddress: <%s>\n\n", host);
            printf("\n\t\tnetmask: <%s>\n\n", netmask);


        }

    }


    freeifaddrs(interfaces);
    return 0;
}