#include<stdio.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string.h>
#include<stdlib.h>

#define Backsize 128
#define IPSIZE 16
#define BUFSIZE 4096

int net_inti(void)
{
	int client_sock;
    char buf[1024];
	if((client_sock=socket(AF_INET,SOCK_STREAM,0))==-1)
	{
		perror("socket call failed");
	}
	struct sockaddr_in serveraddr,clientaddr;
	bzero(&clientaddr,sizeof(clientaddr));
    clientaddr.sin_family=AF_INET;
	clientaddr.sin_port=htons(6666);
	inet_pton(AF_INET,"127.0.0.1",&clientaddr.sin_addr.s_addr);
    
	if((connect(client_sock,(struct sockaddr*)&clientaddr,sizeof(clientaddr)))==-1)
	{
		perror("connect failed");
	}
    
	int recvnum=recv(client_sock,buf,sizeof(buf),0);
	if(recvnum>0)
	{
		printf("recv:%s\n",buf);
	}else
	{
		perror("recv failed");
	}
    return client_sock;
}

int main()
{
	int client_sockfd;
	client_sockfd=net_inti();
	char buf[1024]; 
}
