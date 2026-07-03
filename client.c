#include "socketutil.h"

int main() {

    int sockfd =  CreateTcpIpv4Socket();

    struct sockaddr_in * address= CreateIpv4Adress("127.0.0.1", 8080);


    int results = connect(sockfd, (struct sockaddr *)address, sizeof (* address));

    if (results == 0) {
        printf("Connection successful\n");
    } else {
        printf("Connection failed\n");
    }




    char *name = NULL;
    size_t NameSize = 0;
    printf("please Entre your Namu user : ");
    ssize_t NameCount = getline(&name, &NameSize, stdin);
    if (NameCount > 0 && name[NameCount-1] == '\n')
        name[NameCount-1] = 0;


    char *line = NULL;
    size_t lineSize = 0;
    printf("type and we will send(type exit)...\n");

    char buffer[1024];

    while(1){

        ssize_t CharCount = getline(&line, &lineSize, stdin);
        line[CharCount-1]=0;


        sprintf(buffer, "%s:%s\n", name, line);
        if(CharCount>0){
                if (strcmp(line, "exit\n")==0)
                        break;
        ssize_t amountWasSnet = send(sockfd, buffer, strlen(buffer), 0);
        }
   }
    // printf("the error is : %s ", strerror(errno));
    return 0;

    close(sockfd);
}
