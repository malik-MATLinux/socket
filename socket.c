/*This code is about creating a socket and program similar to the netcat*/

#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

#define IP "98.137.11.163" //yahoo IP
#define PORT 80 //HTTP port 

int main(){

	printf("Hello world\n\n");

	int s;
	struct sockaddr_in sock;
	char *data;
	data = "HEAD / HTTP/1.0\n\r\n\r";
	char buff[512];

	if((s = socket(AF_INET, SOCK_STREAM, 0)) < 0){
		printf("socket initialisation failed");
		return -1;
	};
	
	sock.sin_addr.s_addr = inet_addr(IP);
	sock.sin_port = htons(PORT);
	sock.sin_family = AF_INET;	
	
	if(connect(s, (struct sockaddr *)&sock, sizeof(struct sockaddr_in)) != 0){
		printf("Connect failed\n");
		close(s);
		return -1;
	};

	write(s, data, strlen(data));
	memset(buff, 0, 512);
	read(s, buff, 511);

	close(s);

	printf("%s\n", buff);
	

	return 0;
}
