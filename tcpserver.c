#include<stdio.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string.h>
#include<stdlib.h>

#define Bud 128
#define IPSIZE 16
#define BUFSIZE 4096

int net_inti(void)
{
	int server_sock;
	if((server_sock=socket(AF_INET,SOCK_STREAM,0))==-1)
	{
		perror("sock create error");
	}
	struct sockaddr_in serveraddr,cilentaddr;
	bzero(&serveraddr,sizeof(serveraddr));
	serveraddr.sin_family=AF_INET;
	serveraddr.sin_port=htons(6666);
	inet_pton(AF_INET,"127.0.0.1",&serveraddr.sin_addr.s_addr);

    if((bind(server_sock,(struct sockaddr*)&serveraddr,sizeof(serveraddr)))==-1)
	{
		perror("bind client failed");
	}

	if((listen(server_sock,128))==-1)
	{
		perror("listen failed");
	}

	return server_sock;
}

int main()
{
	int server_sockfd;
    struct sockaddr_in clientaddr;
	int client_sockfd;
    char response[1024]={};
	char clientIp[IPSIZE]={};
	socklen_t addrlen;
	server_sockfd=net_inti();
	printf("TCP Server (127.0.0.1) accpting...\n");
	while(1)
	{
		addrlen=sizeof(clientaddr);
		if((client_sockfd=accept(server_sockfd,(struct sockaddr*)&clientaddr,&addrlen))==-1)
		{
			perror("accept error");
			exit(0);
		}
        bzero(clientIp,IPSIZE);
        inet_ntop(AF_INET,&clientaddr.sin_addr.s_addr,clientIp,IPSIZE);
		printf("client connect success,client ip %s client port: %d\n",clientIp,ntohs(clientaddr.sin_port));
		bzero(response,sizeof(response));
        sprintf(response,"st is a tiancai,(%s) 127.0.0.1 successly..\n",clientIp);
		send(client_sockfd,response,strlen(response),MSG_NOSIGNAL);
		close(client_sockfd);
	}

}
