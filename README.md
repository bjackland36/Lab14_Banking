# Lab14_Banking
Author: Blake Ackland

Course: CPE2600 - 131

Instructor: Dr. Turney

Assignment: Lab 14 - Networking Banking Application

Last Update to README: 12/5/2026 by Blake Ackland

## Description of Program:

This project uses TCP to let a user deposit money, withdraw money, and check their account balance. It has two programs:

* 'client' asks for an account number, sends the user's commands to the server, and prints the response.
* 'server' keeps track of each account's balance as long as it is running and prints successful transactions to the server terminal along with the time and account number.

## Build Instructions:

To build both programs in Ubuntu, type 'make' in the project directory. To build without the Makefile, run:

'''bash
gcc -Wall Client.c -o client
gcc -Wall Server.c -o server -lm
'''

To remove the '.d' and '.o' files and both executables, type 'make clean'.

## Run Instructions:

First, run './server' in one terminal. When it prints 'Server is listening on port 1234', leave it running. Open a second terminal in the same directory and run './client'.

Enter an account number such as 'A22', then enter one command at a time. To switch accounts, type 'exit', run './client' again, and enter another account number. Use Ctrl+C in the server terminal when you're done.

## Program Commands:

* 'deposit <amount>' adds money to the current account.
* 'withdraw <amount>' takes money out if the account has enough to cover the full amount.
* 'balance' shows the current balance.
* 'exit' closes the client so the server can accept another connection.

## Program Limitations:

* The server can hold up to 256 accounts and handles one client at a time.
* Balances stay in memory when a client disconnects. Restarting the server clears all accounts.
* The client connects to '127.0.0.1' on port '1234', so both programs run on the same machine by default.

### Example:

With a new account, 'deposit 50' brings the balance to $50.00. Entering 'withdraw 60' gives the response 'Withdrawal unsuccessful: Insufficient funds'. Entering 'balance' then shows 'Current Balance: $50.00'. A different new account starts at $0.00 even while the first account still has $50.00.