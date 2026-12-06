/**********************************************
*  Filename: TCP Server.c
*  Description: Basic TCP comms
*  Author: Bob Turney
*  Date: 3/7/2024
*  Note: gcc -o Server Server.c
*        ./Client
*        ./Server
***********************************************/  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

// define some constants 
#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1" //"127.0.0.1" $hostname -I
#define SERVER_PORT 1234
#define DEPOSIT 1
#define WITHDRAW -1

struct sockaddr_in server_addr, client_addr;
int mysock, csock, r, len, n;
static double balance;

int server_init();
void print_info(char *account_number, char *action, double amount);

int main (void)
{
  char line[MAX];
  char *account_number, *action, *end, *amount_str;
  double amount;
  server_init();
  while (1) //Try to accept a client request
  {
    printf("server: accepting new connection ...\n");
    len = sizeof(client_addr);
    csock = accept(mysock, (struct sockaddr *)&client_addr, &len);
    if (csock < 0)
    {
      printf("server accept error \n");
    }
    printf("server accepted a client connection from \n");
    //printf("Client: IP= %s port=%d", inet_ntoa(client_addr.sin_addr.s_addr), ntohs(client_addr.sin_port));
    printf("Client: IP= %s port=%d \n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
  
  while(1)
  {
    //n = read(csock, line, MAX);
    n = recvfrom(csock, line, MAX, 0, NULL, NULL);
    if (n == 0)
    {
      printf("server client died, server loops\n");
      close(csock);
      break;
    }
    account_number = strtok(line, " ,\t\r\n");
    action = strtok(NULL, " ,\t\r\n");
    amount_str = strtok(NULL, " ,\t\r\n");
    if (amount_str != NULL)
    {
      amount = strtod(amount_str, &end);
    }
    //Send back balance
    if (strcmp(action, "balance") == 0)
    {
      //line becomes balance
      snprintf(line, sizeof line, "Current Balance: $%.2f", balance);
      // write back to client
      n = sendto(csock, line, MAX, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
    }
    else
    {
      char temp[MAX];

      if (amount_str == NULL || *end != '\0' || !isfinite(amount) || amount < 0)
      {
          snprintf(temp, sizeof temp, "Invalid amount");
      }
      else if (strcmp(action, "withdraw") == 0 && amount > balance)
      {
          snprintf(temp, sizeof temp, "Withdrawal unsuccessful: Insufficient funds");
      }
      else
      {
        if (strcmp(action, "withdraw") == 0)
        {
          action = "withdrawal";
        }
        print_info(account_number, action, amount);
        snprintf(temp, sizeof temp, "%s of $%.2f successful. New balance: $%.2f", action, amount, balance);
      } 
      snprintf(line, sizeof line, "%s", temp);
      // write back to client
      n = sendto(csock, line, MAX, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
    }
  }
  }
  return 0;
}

//Transaction log
void print_info(char *account_number, char *action, double amount)
{
  time_t current_time = time(NULL);
  printf("%s", ctime(&current_time));
  if(strcmp(action, "withdrawal") == 0)
  {
    
    balance += WITHDRAW * amount;
    printf("   - Account: %s - %s of $%.2f successful. New balance: $%.2f\n", account_number, action, amount, balance);
  }
  else if (strcmp(action, "deposit") == 0)
  {
    balance += DEPOSIT * amount;
    printf("   - Account: %s - %s of $%.2f successful. New balance: $%.2f\n", account_number, action, amount, balance);
  }
}

int server_init()
{
  printf("create stream socket\n");
  mysock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (mysock < 0)
  {
    printf("socket call failed\n");
  }
  printf("fill server address with host IP and Port number\n");
  server_addr.sin_family = AF_INET;
  //inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(SERVER_PORT);
  printf("bind the socket\n");
  r = bind(mysock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (r<0)
  {
    printf("bind failed\n");
  }
  printf("server is listening  ...\n");
  listen(mysock, 5); // queue length of 5
  printf("server init done\n");
  return 0;
}