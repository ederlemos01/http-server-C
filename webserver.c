#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>

void send_html(int clientsocketFD, const char *file_path){
  FILE *html_file = fopen(file_path, "r");

  char buffer[4024];
  int  byteslidos;

  char *http_header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
  send(clientsocketFD, http_header, strlen(http_header), 0);
  
  byteslidos = fread(buffer, 1, 4024, html_file);
  send(clientsocketFD, buffer, byteslidos, 0);

  fclose(html_file);


}


int main (){

  int serverFD = socket(AF_INET, SOCK_STREAM, 0);
  
  struct sockaddr_in serverAddr;
  
  serverAddr.sin_family = AF_INET;
  serverAddr.sin_addr.s_addr = INADDR_ANY;
  serverAddr.sin_port = htons(8080);
  
  int result = bind(serverFD, (const struct sockaddr *) &serverAddr, sizeof(serverAddr));

  if (result == 0)
      printf("server on\n");

  int result2 = listen(serverFD, 10);
  
  while(1){
  int clientFD = accept(serverFD, 0, 0);
  char msg[1024];
  recv(clientFD, msg, 1024, 0);
  
  send_html(clientFD, "index.html");
  close(clientFD);
  }




  
   
}
