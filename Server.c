/**********************************************
*  Filename: Server.c
*  Description: This program listens for clients over TCP and handles
*     deposits, withdrawals, and balance checks. It keeps track of each
*     account's balance and prints transactions to the terminal.
*  Author: Blake Ackland
*  Date: 12/5/2026
*  Note: gcc -o server Server.c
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
#include <time.h>
#include <math.h>

// define some constants
#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1" //"127.0.0.1" $hostname -I
#define SERVER_PORT 1234
#define DEPOSIT 1
#define WITHDRAW -1

// Declare variables
struct sockaddr_in server_addr, client_addr;
int mysock, csock, r, n;
socklen_t len;
struct Account
{
  char number[MAX];
  double balance;
};

static int account_count = 0;
static struct Account accounts[MAX];

// Declare functions
int server_init();
struct Account *get_account(const char *account_number);
void print_info(struct Account *account, char *action, double amount);

int main (void)
{
  // Declare function variables
  char line[MAX];
  char *account_number, *action, *end, *amount_str;
  double amount;

  // Initialize server
  server_init();
  while (1) // Try to accept a client request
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
  
    // Enter infinite loop
    while(1)
    {
      //n = read(csock, line, MAX);
      // Get line from server
      n = recvfrom(csock, line, MAX, 0, NULL, NULL);
      // Print error if client unresponsive
      if (n == 0)
      {
        printf("server client died, server loops\n");
        close(csock);
        break;
      }

      // Tokenize line for format "123 deposit 7.77" or "123 balance"
      account_number = strtok(line, " ,\t\r\n");
      action = strtok(NULL, " ,\t\r\n");
      amount_str = strtok(NULL, " ,\t\r\n");
      // Turn amount to double if 3rd token is present
      if (amount_str != NULL)
      {
        amount = strtod(amount_str, &end);
      }
      struct Account *account = NULL;
      // Get account based on account number
      if (account_number != NULL && action != NULL)
      {
        account = get_account(account_number);
      }
      // Print error if format incorrect
      if (account_number == NULL || action == NULL)
      {
        snprintf(line, sizeof line, "Invalid request");
        n = sendto(csock, line, MAX, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
      }
      // Print error if too many accounts
      else if (account == NULL)
      {
        snprintf(line, sizeof line, "Account limit reached");
        n = sendto(csock, line, MAX, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
      }
      // Send back balance if requested
      else if (strcmp(action, "balance") == 0)
      {
        // line becomes balance
        snprintf(line, sizeof line, "Current Balance: $%.2f", account->balance);
        // Write back to client
        n = sendto(csock, line, MAX, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
      }
      // Otherwise withdraw or deposit money and send back confirmation
      else
      {
        char temp[MAX];

        if (amount_str == NULL || *end != '\0' || !isfinite(amount) || amount < 0)
        {
            snprintf(temp, sizeof temp, "Invalid amount");
        }
        // Error if overdraft
        else if (strcmp(action, "withdraw") == 0 && amount > account->balance)
        {
            snprintf(temp, sizeof temp, "Withdrawal unsuccessful: Insufficient funds");
        }
        else
        {
          // Change action for print_info
          if (strcmp(action, "withdraw") == 0)
          {
            action = "withdrawal";
          }
          // Print info to server
          print_info(account, action, amount);
          // Create confirmation for client
          snprintf(temp, sizeof temp, "%s of $%.2f successful. New balance: $%.2f", action, amount, account->balance);
        } 
        snprintf(line, sizeof line, "%s", temp);
        // Write back to client
        n = sendto(csock, line, MAX, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
      }
    }
  }
  return 0;
}

// Gets account information via a struct
struct Account *get_account(const char *account_number)
{
  // Look through accounts in memory
  for (int i = 0; i < account_count; i++)
  {
    if (strcmp(accounts[i].number, account_number) == 0)
    {
      return &accounts[i];
    }
  }

  if (account_count == MAX)
  {
    return NULL;
  }

  struct Account *account = &accounts[account_count++];
  strcpy(account->number, account_number);
  account->balance = 0.0;
  return account;
}

// Transaction log
void print_info(struct Account *account, char *action, double amount)
{
  time_t current_time = time(NULL);
  printf("%s", ctime(&current_time));
  if(strcmp(action, "withdrawal") == 0)
  {
    account->balance += WITHDRAW * amount;
    printf("   - Account: %s - %s of $%.2f successful. New balance: $%.2f\n", account->number, action, amount, account->balance);
  }
  else if (strcmp(action, "deposit") == 0)
  {
    account->balance += DEPOSIT * amount;
    printf("   - Account: %s - %s of $%.2f successful. New balance: $%.2f\n", account->number, action, amount, account->balance);
  }
}

// Server initialization
int server_init()
{
  //printf("create stream socket\n");
  mysock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (mysock < 0)
  {
    printf("socket call failed\n");
  }
  //printf("fill server address with host IP and Port number\n");
  server_addr.sin_family = AF_INET;
  //inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(SERVER_PORT);
  //printf("bind the socket\n");
  r = bind(mysock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (r<0)
  {
    printf("bind failed\n");
  }
  printf("Server is listening on port %d\n", SERVER_PORT);
  listen(mysock, 5); // queue length of 5
  //printf("server init done\n");
  return 0;
}