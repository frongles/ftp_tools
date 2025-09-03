#ifndef FTP_TOOLS
#define FTP_TOOLS

// Receive buffer initial size
#define FTP_BUFF 1024

// Sends a null terminated string msg to an ftp connection
int ftp_send(int sockfd, char* msg);

// Reads a response from ftp connection and prints it to stdout
int print_ftp_resp(int sockfd);

// Separates the code and message from a ftp response
void get_ftp_code_msg(char* response, char* code, char* msg);

// Separates the IP address (host) and port number (service) from the ftp PASV response
void get_pasv_addr_serv(char* msg, char* host, char* service);

// Reads from ftp connection until message is complete, returning a pointer to a malloced array
char* read_multiline(int sockfd);

#endif