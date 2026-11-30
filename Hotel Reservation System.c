#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define FILE_NAME "hotel_bookings.dat"

// Structure representing a Room and its Booking Details
struct Room {
    int roomNumber;
    char roomType[20];     // e.g., Single, Double, Deluxe, Suite
    float pricePerNight;
    int isBooked;          // 1 = Booked, 0 = Available
    char guestName[50];
    int days;
};

// Helper function for case-insensitive string comparison
int compareIgnoreCase(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        if (tolower((unsigned char)*s1) != tolower((unsigned char)*s2)) {
            return 0; // Not equal
        }
        s1++;
        s2++;
    }
    return (*s1 == '\0' && *s2 == '\0');
}

// Function to add a new booking record to the file
void bookRoom() {
    FILE *fp = fopen(FILE_NAME, "ab"); // Open in append-binary mode
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    struct Room r;
    printf("\n--- New Room Booking ---\n");
    printf("Enter Room Number: ");
    scanf("%d", &r.roomNumber);
    getchar(); // Clear newline from buffer

    printf("Enter Room Type (Single / Double / Deluxe / Suite): ");
    fgets(r.roomType, sizeof(r.roomType), stdin);
    r.roomType[strcspn(r.roomType, "\n")] = '\0'; // Remove trailing newline

    printf("Enter Price per Night (INR): ");
    scanf("%f", &r.pricePerNight);
    getchar();

    printf("Enter Guest Name: ");
    fgets(r.guestName, sizeof(r.guestName), stdin);
    r.guestName[strcspn(r.guestName, "\n")] = '\0';

    printf("Enter Number of Days: ");
    scanf("%d", &r.days);

    r.isBooked = 1; // Mark room as booked

    fwrite(&r, sizeof(struct Room), 1, fp);
    fclose(fp);

    printf("\nBooking saved! Total Bill: Rs. %.2f\n", r.pricePerNight * r.days);
}

// Function to display all booking records from the file
void displayAllBookings() {
    FILE *fp = fopen(FILE_NAME, "rb"); // Open in read-binary mode
    if (fp == NULL) {
        printf("\nNo booking records found.\n");
        return;
    }

    struct Room r;
    int count = 0;

    printf("\n===========================================================================\n");
    printf("%-8s %-12s %-20s %-12s %-6s %-12s\n",
           "Room No", "Type", "Guest Name", "Price/Night", "Days", "Total Bill");
    printf("===========================================================================\n");

    while (fread(&r, sizeof(struct Room), 1, fp) == 1) {
        if (r.isBooked) {
            printf("%-8d %-12s %-20s %-12.2f %-6d %-12.2f\n",
                   r.roomNumber, r.roomType, r.guestName,
                   r.pricePerNight, r.days, r.pricePerNight * r.days);
            count++;
        }
    }

    if (count == 0) {
        printf("No active bookings in the file.\n");
    }
    printf("===========================================================================\n");

    fclose(fp);
}

// Function to search bookings by Room Type
void searchByRoomType() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nNo booking records found.\n");
        return;
    }

    char searchType[20];
    getchar(); // Clear buffer before fgets
    printf("\nEnter Room Type to search (Single / Double / Deluxe / Suite): ");
    fgets(searchType, sizeof(searchType), stdin);
    searchType[strcspn(searchType, "\n")] = '\0';

    struct Room r;
    int found = 0;

    printf("\n--- Search Results for '%s' Rooms ---\n", searchType);
    printf("---------------------------------------------------------------------------\n");
    printf("%-8s %-12s %-20s %-12s %-6s %-12s\n",
           "Room No", "Type", "Guest Name", "Price/Night", "Days", "Total Bill");
    printf("---------------------------------------------------------------------------\n");

    while (fread(&r, sizeof(struct Room), 1, fp) == 1) {
        if (r.isBooked && compareIgnoreCase(r.roomType, searchType)) {
            printf("%-8d %-12s %-20s %-12.2f %-6d %-12.2f\n",
                   r.roomNumber, r.roomType, r.guestName,
                   r.pricePerNight, r.days, r.pricePerNight * r.days);
            found = 1;
        }
    }

    if (!found) {
        printf("No bookings found for room type: %s\n", searchType);
    }
    printf("---------------------------------------------------------------------------\n");

    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n=== HOTEL RESERVATION SYSTEM ===\n");
        printf("1. Book a Room\n");
        printf("2. View All Bookings\n");
        printf("3. Search Bookings by Room Type\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                bookRoom();
                break;
            case 2:
                displayAllBookings();
                break;
            case 3:
                searchByRoomType();
                break;
            case 4:
                printf("Exiting system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
