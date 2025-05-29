#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#define LOG_TAG "[main]"
#include "log.h"
#include "ftp_tools.h"
#include "sock_util.h"

int tcp_to_file(int sockfd, char* filename);

int main(void) {

    int sockfd = connect_to_server("ftp.bom.gov.au", "ftp");

    char* buffer = read_multiline(sockfd);
    printf("%s\n", buffer);

    ftp_send(sockfd, "USER anonymous");

    print_ftp_resp(sockfd);

    ftp_send(sockfd, "PASS");

    print_ftp_resp(sockfd);

    ftp_send(sockfd, "CWD anon/gen/fwo");

    print_ftp_resp(sockfd);

    ftp_send(sockfd, "PASV");

    int n = recv(sockfd, buffer, 127, 0);
    buffer[n] = '\0';
    char host[64], service[64];
    get_pasv_addr_serv(buffer, host, service);
    printf("%s\n", buffer);

    int sock2 = connect_to_server(host, service);

    ftp_send(sockfd, "RETR IDV10450.xml");

    print_ftp_resp(sockfd);

    tcp_to_file(sock2, "filename");
    close(sock2);

    ftp_send(sockfd, "QUIT");

    print_ftp_resp(sockfd);

    free(buffer);
    close(sockfd);

    /*char host[128];
    char service[128];
    get_pasv_addr_serv(buffer, host, service);
    LOG("recieved: %s", buffer);
    LOG("host: %s", host);
    LOG("port: %s", service); */
}



int tcp_to_file(int sockfd, char* filename) {

    char temp[TCP_BUFF];
    int n = 0;
    
    FILE* fp = fopen(filename, "w");
    
    while((n = recv(sockfd, temp, TCP_BUFF, 0)) > 0) {
        fwrite(temp, sizeof(char), n, fp);
    } 
    fclose(fp);
    return 0;
}