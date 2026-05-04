#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SEATS 1000
#define TICKET_PRICE 500
#define CURRENCY "Rs"

struct Ticket {
	int seatNumber;
	char passengerName[50];
	int isReserved;
	int price;
};

struct Ticket stadium[MAX_SEATS];

// Clears the buffer to prevent the menu choice from skipping the name input
void clearBuffer() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

void initializeSystem() {
	for (int i = 0; i < MAX_SEATS; i++) {
		stadium[i].seatNumber = i + 1;
		stadium[i].isReserved = 0;
		stadium[i].price = TICKET_PRICE;
		strcpy(stadium[i].passengerName, "Empty");
	}
}

void displayStatus() {
	printf("\n--- SEATING CHART (Price per seat: %s%d) ---\n", CURRENCY, TICKET_PRICE);
	printf("%-10s %-12s %-10s %-20s\n", "Seat No.", "Status", "Price", "Passenger");
	printf("------------------------------------------------------------\n");

	for (int i = 0; i < MAX_SEATS; i++) {
		printf("[%02d]\t\t%-12s %s%-8d %s\n",
		       stadium[i].seatNumber,
		       stadium[i].isReserved ? "RESERVED" : "AVAILABLE",
		       CURRENCY,
		       stadium[i].price,
		       stadium[i].passengerName);
	}
}

void bookTicket() {
	int seatNo;
	printf("\nEnter seat number (1-%d): ", MAX_SEATS);

	if (scanf("%d", &seatNo) != 1) {
		printf("Error: Invalid numeric input.\n");
		clearBuffer();
		return;
	}
	clearBuffer();

	if (seatNo < 1 || seatNo > MAX_SEATS) {
		printf("Error: Seat %d does not exist!\n", seatNo);
	} else if (stadium[seatNo - 1].isReserved == 1) {
		printf("Error: Seat %d is already taken by %s.\n",
		       seatNo, stadium[seatNo - 1].passengerName);
	} else {
		printf("Enter Passenger Name: ");
		fgets(stadium[seatNo - 1].passengerName, 50, stdin);
		stadium[seatNo - 1].passengerName[strcspn(stadium[seatNo - 1].passengerName, "\n")] = 0;

		stadium[seatNo - 1].isReserved = 1;

		printf("Success: Booking confirmed! Total amount paid: %s%d\n",
		       CURRENCY, stadium[seatNo - 1].price);
	}
}

void searchPassenger() {
	char name[50];
	int found = 0;

	printf("\nEnter Passenger Name to search: ");
	fgets(name, 50, stdin);
	name[strcspn(name, "\n")] = 0;

	for (int i = 0; i < MAX_SEATS; i++) {
		if (stadium[i].isReserved && strcmp(stadium[i].passengerName, name) == 0) {
			printf("Passenger %s found at Seat Number: %d (Paid: %s%d)\n",
			       name, stadium[i].seatNumber, CURRENCY, stadium[i].price);
			found = 1;
			break;
		}
	}
	if (!found) printf("No booking found under the name '%s'.\n", name);
}

void cancelTicket() {
	int seatNo;
	printf("\nEnter seat number to cancel (1-%d): ", MAX_SEATS);
	if (scanf("%d", &seatNo) != 1) {
		printf("Error: Invalid input.\n");
		clearBuffer();
		return;
	}
	clearBuffer();

	if (seatNo < 1 || seatNo > MAX_SEATS) {
		printf("Error: Invalid seat number.\n");
	} else if (stadium[seatNo - 1].isReserved == 0) {
		printf("Error: Seat is already available.\n");
	} else {
		printf("Cancelling booking for %s...\n", stadium[seatNo - 1].passengerName);
		stadium[seatNo - 1].isReserved = 0;
		strcpy(stadium[seatNo - 1].passengerName, "Empty");
		printf("Success: Booking cancelled. Amount %s%d refunded.\n", CURRENCY, TICKET_PRICE);
	}
}

int main() {
	char choiceStr[10];
	int choice;
	initializeSystem();

	while (1) {
		printf("\n===============================");
		printf("\n   STADIUM TICKETING SYSTEM");
		printf("\n===============================");
		printf("\n1) View Seating chart");
		printf("\n2) Book ticket (%s%d)", CURRENCY, TICKET_PRICE);
		printf("\n3) Search passenger");
		printf("\n4) Cancel a ticket");
		printf("\n5) Exit");
		printf("\nEnter choice: ");

		if (fgets(choiceStr, sizeof(choiceStr), stdin) == NULL) break;
		choice = atoi(choiceStr);

		switch (choice) {
		case 1:
			displayStatus();
			break;
		case 2:
			bookTicket();
			break;
		case 3:
			searchPassenger();
			break;
		case 4:
			cancelTicket();
			break;
		case 5:
			printf("Exiting system...\n");
			return 0;
		default:
			printf("Invalid option.\n");
		}
	}
	return 0;
}