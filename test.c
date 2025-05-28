#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>

#define LOG_TAG "[main]"
#include "log.h"
#include "ftp_tools.h"
#include "sock_util.h"

int main(void) {
    verbose = 1;
    int sockfd = connect_to_server("ftp.bom.gov.au", "ftp");

    char* buffer = read_multiline(sockfd);
    printf("%s\n", buffer);

    send(sockfd, "USER anonymous\r\n", 16, 0);
    LOG("SEND: USER anonymous");

    int n = recv(sockfd, buffer, 127, 0);
    buffer[n] = '\0';
    printf("%s\n", buffer);

    send(sockfd, "PASS\r\n", 6, 0);
    LOG("SEND: PASS");

    n = recv(sockfd, buffer, 127, 0);
    buffer[n] = '\0';
    printf("%s\n", buffer);

    send(sockfd, "CWD anon/gen/fwo\r\n", 18, 0);
    LOG("SEND: CWD anon/gen/fwo");

    n = recv(sockfd, buffer, 127, 0);
    buffer[n] = '\0';
    printf("%s\n", buffer);

    LOG("SEND: PASV");
    send(sockfd, "PASV\r\n", 6, 0);

    n = recv(sockfd, buffer, 127, 0);
    buffer[n] = '\0';
    char host[64], service[64];
    get_pasv_addr_serv(buffer, host, service);
    printf("%s\n", buffer);
    LOG("host: %s", host);
    LOG("serv: %s", service);

    int sock2 = connect_to_server(host, service);
    tcp_to_file(sock2, "filename");

    LOG("SEND: QUIT");
    send(sockfd, "QUIT\r\n", 6, 0);

    n = recv(sockfd, buffer, 127, 0);
    buffer[n] = '\0';
    printf("%s\n", buffer);
    free(buffer);
    close(sockfd);
    /*char host[128];
    char service[128];
    get_pasv_addr_serv(buffer, host, service);
    LOG("recieved: %s", buffer);
    LOG("host: %s", host);
    LOG("port: %s", service); */
}

