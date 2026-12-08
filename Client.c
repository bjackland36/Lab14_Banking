/**********************************************
*  Filename: Client.c
*  Description: This program connects to the bank server over TCP and asks
*     the user for their account number. It sends deposit, withdrawal, and
*     balance requests to the server and prints the response.
*  Author: Blake Ackland
*  Date: 12/5/2026
*  Note: gcc -o client Client.c
*        ./client
*        ./server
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

// define some constants
#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1" //"127.0.0.1" $hostname -I
#define SERVER_PORT 1234

// Declare variables
struct sockaddr_in server_addr;
int sock, r, n;

// Declare functions
int client_init();

int main (void)
{
  // Declare variables
  char ans[MAX], action_amount[(MAX / 2) - 1];
  char line[MAX] = "";
  char account_number[(MAX / 2) - 1] = "";
  char *action, *amount;

  // Initialize client
  client_init();
  
  // Get account number
  while(strcmp(account_number, "\n") == 0 || strcmp(account_number, "") == 0 || strcmp(account_number, " ") == 0)
  {
    printf("Enter account number: ");
    bzero(account_number, (MAX / 2) - 1);
    fgets(account_number, (MAX / 2) - 1, stdin);
    account_number[strlen(account_number)-1] = 0; // remove the \n
    // Loop until account number is appropriate format
    if (strcmp(account_number, "\n") == 0 || strcmp(account_number, "") == 0 || strcmp(account_number, " ") == 0)
    {
      printf("Please enter a valid account number\n");
    }
  }

  while (strcmp(line,"quit")) // processing loop
  {
    // Get action and amount
    printf("Enter command (withdraw <amount>, deposit <amount>, balance, exit): ");
    bzero(action_amount, (MAX / 2) - 1);
    // Check for proper format
    if ((strcmp(fgets(action_amount, (MAX / 2) - 1, stdin), "\n") != 0))
    {
      // Tokenize to action and amount
      action = strtok(action_amount, " ,\t\r\n");
      amount = strtok(NULL, " ,\t\r\n");

      // Exit upon request
      if (action != NULL && strcmp(action, "exit") == 0)
      {
        return 0;
      }

      // Make line format "123 balance" if balance is requested
      if (action != NULL && strcmp(action, "balance") == 0 && amount == NULL)
      {
        snprintf(line, sizeof line, "%s %s", account_number, action);
      }

      else if (action == NULL || amount == NULL || (strcmp(action, "withdraw") != 0 && strcmp(action, "deposit") != 0))
      {
        line[0] = '\0';
        printf("Invalid format, please try again\n");
      }

      // Otherwise make line format "123 withdraw 12.55"
      else
      {
        snprintf(line, sizeof line, "%s %s %s", account_number, action, amount);
      }
      if (line[0] != '\0')
      {
        // Write to server and read back server response
          n = write(sock, line, MAX);
          n = read(sock, ans, MAX);
          printf("Server response: %s\n", ans);
      }
    }
    else 
    {
      printf("Invalid format, please try again\n");
    }
  }
  return 0;
}

// Client initialization
int client_init()
{
  //printf("create stream socket\n");
  sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (sock < 0)
  {
    printf("socket call failed\n");
  }
  //printf("fill server address with host IP and Port number\n");
  server_addr.sin_family = AF_INET;
  inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
  //server_addr.sin_addr.s_addr = htonl(INADDR_ANY);//**********
  server_addr.sin_port = htons(SERVER_PORT);
  //printf("connect to server\n");
  r = connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (r<0)
  {
    printf("connect failed\n");
  }
 // printf("connected ok  ...\n");
  
  //printf("client init done\n");

  return 0;
}