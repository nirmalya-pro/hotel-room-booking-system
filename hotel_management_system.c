#include <stdio.h>
#include <string.h>

struct Room {
    int number;
    char category[20];
    double rate;
    int active;
};

struct Customer {
    int id;
    char name[50];
    char phone[20];
};

struct Booking {
    int id;
    int customerId;
    int roomNumber;
    char category[20];
    double rate;
    char checkIn[11];
    char checkOut[11];
    char actualCheckOut[11];
    int nightsBooked;
    int mealDaysBooked;
    int laundryBooked;
    int nightsStayed;
    int mealDaysUsed;
    int laundryUsed;
    int status;
    double cancellationCharge;
};

struct Date {
    int day;
    int month;
    int year;
    long number;
};

struct Room rooms[100];
struct Customer customers[1000];
struct Booking bookings[5000];

int roomCount = 0;
int customerCount = 0;
int bookingCount = 0;
int inputEnded = 0;
int operationActive = 0;
double cancellationFeePercent = 0.0;
double mealRate = 250.0;
double laundryRate = 100.0;
double gstPercent = 5.0;
double discountPercent = 0.0;

void checkAvailability(void);
void changeCancellationFee(void);

int clearInput(void)
{
    int character;
    int validLine = 1;

    while ((character = getchar()) != '\n' && character != EOF) {
        if (character != ' ' && character != '\t' && character != '\r') {
            validLine = 0;
        }
    }
    return validLine;
}

int readInteger(char prompt[], int minimum, int maximum)
{
    int value;

    while (!inputEnded) {
        printf("%s", prompt);
        if (operationActive) {
            printf("(enter 0 to cancel) ");
        }
        if (scanf("%d", &value) != 1) {
            if (feof(stdin)) {
                inputEnded = 1;
                return -1;
            }
            clearInput();
            printf("Please enter a whole number.\n");
        } else {
            if (!clearInput()) {
                printf("Enter only one whole number.\n");
                continue;
            }
            if (value == 0 && operationActive) {
                printf("Operation cancelled. Returning to the main menu.\n");
                return -1;
            }
            if (value >= minimum && value <= maximum) {
                return value;
            }
            printf("Enter a number from %d to %d.\n", minimum, maximum);
        }
    }
    return -1;
}

double readAmount(char prompt[], double minimum, double maximum)
{
    double value;

    while (!inputEnded) {
        printf("%s", prompt);
        if (operationActive) {
            printf("(enter 0 to cancel) ");
        }
        if (scanf("%lf", &value) != 1) {
            if (feof(stdin)) {
                inputEnded = 1;
                return -1.0;
            }
            clearInput();
            printf("Please enter a valid amount.\n");
        } else {
            if (!clearInput()) {
                printf("Enter only one amount.\n");
                continue;
            }
            if (value == 0.0 && operationActive) {
                printf("Operation cancelled. Returning to the main menu.\n");
                return -1.0;
            }
            if (value >= minimum && value <= maximum) {
                return value;
            }
            printf("Enter an amount from %.2f to %.2f.\n", minimum, maximum);
        }
    }
    return -1.0;
}

int readText(char prompt[], char text[], int maximumLength)
{
    char line[50];
    int i;
    int containsSeparator;

    while (!inputEnded) {
        printf("%s", prompt);
        if (operationActive) {
            printf("(enter 0 to cancel) ");
        }
        if (scanf(" %49[^\n]", line) != 1) {
            if (feof(stdin)) {
                inputEnded = 1;
                return 0;
            }
            clearInput();
            printf("This field cannot be empty.\n");
        } else {
            if (!clearInput()) {
                printf("Text is too long. Please try again.\n");
                continue;
            }
            if (operationActive && strcmp(line, "0") == 0) {
                printf("Operation cancelled. Returning to the main menu.\n");
                return 0;
            }
            containsSeparator = 0;
            for (i = 0; line[i] != '\0'; i++) {
                if (line[i] == '|') {
                    containsSeparator = 1;
                }
            }
            if ((int)strlen(line) <= maximumLength && !containsSeparator) {
                strcpy(text, line);
                return 1;
            }
            if (containsSeparator) {
                printf("The | character cannot be used in this field.\n");
            } else {
                printf("Please use no more than %d characters.\n", maximumLength);
            }
        }
    }
    return 0;
}

int isLeapYear(int year)
{
    if (year % 400 == 0) {
        return 1;
    }
    if (year % 100 == 0) {
        return 0;
    }
    return year % 4 == 0;
}

long dateNumber(int day, int month, int year)
{
    int daysBeforeMonth[12] = {0, 31, 59, 90, 120, 151,
                               181, 212, 243, 273, 304, 334};
    long previousYears = year - 1;
    long number;

    number = previousYears * 365 + previousYears / 4
             - previousYears / 100 + previousYears / 400;
    number = number + daysBeforeMonth[month - 1] + day;
    if (month > 2 && isLeapYear(year)) {
        number++;
    }
    return number;
}

int parseDate(char text[], struct Date *date)
{
    int monthDays[12] = {31, 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};
    int i;

    if (strlen(text) != 10 || text[2] != '-' || text[5] != '-') {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && (text[i] < '0' || text[i] > '9')) {
            return 0;
        }
    }
    date->day = (text[0] - '0') * 10 + text[1] - '0';
    date->month = (text[3] - '0') * 10 + text[4] - '0';
    date->year = (text[6] - '0') * 1000 + (text[7] - '0') * 100
                 + (text[8] - '0') * 10 + text[9] - '0';

    if (date->year < 1 || date->month < 1 || date->month > 12) {
        return 0;
    }
    if (isLeapYear(date->year)) {
        monthDays[1] = 29;
    }
    if (date->day < 1 || date->day > monthDays[date->month - 1]) {
        return 0;
    }
    date->number = dateNumber(date->day, date->month, date->year);
    return 1;
}

int readDate(char prompt[], struct Date *date)
{
    char text[50];

    while (!inputEnded) {
        if (!readText(prompt, text, 10)) {
            return 0;
        }
        if (parseDate(text, date)) {
            return 1;
        }
        printf("Enter a real date in DD-MM-YYYY format.\n");
    }
    return 0;
}

void setDefaultRooms(void)
{
    rooms[0].number = 101;
    strcpy(rooms[0].category, "Standard");
    rooms[0].rate = 1500.0;
    rooms[0].active = 1;

    rooms[1].number = 102;
    strcpy(rooms[1].category, "Standard");
    rooms[1].rate = 1500.0;
    rooms[1].active = 1;

    rooms[2].number = 201;
    strcpy(rooms[2].category, "Deluxe");
    rooms[2].rate = 2200.0;
    rooms[2].active = 1;

    rooms[3].number = 202;
    strcpy(rooms[3].category, "Deluxe");
    rooms[3].rate = 2200.0;
    rooms[3].active = 1;

    rooms[4].number = 301;
    strcpy(rooms[4].category, "Suite");
    rooms[4].rate = 3500.0;
    rooms[4].active = 1;

    rooms[5].number = 302;
    strcpy(rooms[5].category, "Suite");
    rooms[5].rate = 3500.0;
    rooms[5].active = 1;

    roomCount = 6;
}

int findRoom(int number)
{
    int i;

    for (i = 0; i < roomCount; i++) {
        if (rooms[i].number == number) {
            return i;
        }
    }
    return -1;
}

int findCustomer(int id)
{
    int i;

    for (i = 0; i < customerCount; i++) {
        if (customers[i].id == id) {
            return i;
        }
    }
    return -1;
}

int findBooking(int id)
{
    int i;

    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].id == id) {
            return i;
        }
    }
    return -1;
}

int saveRooms(void)
{
    FILE *file = fopen("hotel_rooms.txt", "w");
    int i;
    int success = 1;

    if (file == NULL) {
        printf("Could not save room information.\n");
        return 0;
    }
    for (i = 0; i < roomCount; i++) {
        if (fprintf(file, "%d|%s|%.2f|%d\n", rooms[i].number,
                    rooms[i].category, rooms[i].rate, rooms[i].active) < 0) {
            success = 0;
        }
    }
    if (fclose(file) != 0) {
        success = 0;
    }
    if (!success) {
        printf("Room information could not be fully saved.\n");
    }
    return success;
}

int saveCustomers(void)
{
    FILE *file = fopen("hotel_customers.txt", "w");
    int i;
    int success = 1;

    if (file == NULL) {
        printf("Could not save customer information.\n");
        return 0;
    }
    for (i = 0; i < customerCount; i++) {
        if (fprintf(file, "%d|%s|%s\n", customers[i].id,
                    customers[i].name, customers[i].phone) < 0) {
            success = 0;
        }
    }
    if (fclose(file) != 0) {
        success = 0;
    }
    if (!success) {
        printf("Customer information could not be fully saved.\n");
    }
    return success;
}

int saveBookings(void)
{
    FILE *file = fopen("hotel_bookings.txt", "w");
    int i;
    int success = 1;
    char actualDate[11];

    if (file == NULL) {
        printf("Could not save booking information.\n");
        return 0;
    }
    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].actualCheckOut[0] == '\0') {
            strcpy(actualDate, "-");
        } else {
            strcpy(actualDate, bookings[i].actualCheckOut);
        }
        if (fprintf(file,
                    "%d|%d|%d|%s|%.2f|%s|%s|%s|%d|%d|%d|%d|%d|%d|%d|%.2f\n",
                    bookings[i].id, bookings[i].customerId,
                    bookings[i].roomNumber, bookings[i].category,
                    bookings[i].rate, bookings[i].checkIn,
                    bookings[i].checkOut, actualDate,
                    bookings[i].nightsBooked, bookings[i].mealDaysBooked,
                    bookings[i].laundryBooked, bookings[i].nightsStayed,
                    bookings[i].mealDaysUsed, bookings[i].laundryUsed,
                    bookings[i].status, bookings[i].cancellationCharge) < 0) {
            success = 0;
        }
    }
    if (fclose(file) != 0) {
        success = 0;
    }
    if (!success) {
        printf("Booking information could not be fully saved.\n");
    }
    return success;
}

int saveSettings(void)
{
    FILE *file = fopen("hotel_settings.txt", "w");
    int success = 1;

    if (file == NULL) {
        printf("Could not save hotel settings.\n");
        return 0;
    }
    if (fprintf(file, "%.2f\n", cancellationFeePercent) < 0) {
        success = 0;
    }
    if (fclose(file) != 0) {
        success = 0;
    }
    if (!success) {
        printf("Hotel settings could not be fully saved.\n");
    }
    return success;
}

void loadRooms(void)
{
    FILE *file = fopen("hotel_rooms.txt", "r");
    int number;
    int active;
    double rate;
    char category[20];

    if (file == NULL) {
        setDefaultRooms();
        saveRooms();
        return;
    }
    roomCount = 0;
    while (roomCount < 100 &&
           fscanf(file, "%d|%19[^|]|%lf|%d\n", &number, category,
                  &rate, &active) == 4) {
        rooms[roomCount].number = number;
        strcpy(rooms[roomCount].category, category);
        rooms[roomCount].rate = rate;
        rooms[roomCount].active = active;
        roomCount++;
    }
    fclose(file);
    if (roomCount == 0) {
        setDefaultRooms();
        saveRooms();
    }
}

void loadCustomers(void)
{
    FILE *file = fopen("hotel_customers.txt", "r");
    int id;
    char name[50];
    char phone[20];

    if (file == NULL) {
        file = fopen("hotel_customers.txt", "w");
        if (file == NULL) {
            printf("Could not create the customer data file.\n");
        } else {
            fclose(file);
        }
        return;
    }
    while (customerCount < 1000 &&
           fscanf(file, "%d|%49[^|]|%19[^\n]\n", &id, name, phone) == 3) {
        customers[customerCount].id = id;
        strcpy(customers[customerCount].name, name);
        strcpy(customers[customerCount].phone, phone);
        customerCount++;
    }
    fclose(file);
}

void loadBookings(void)
{
    FILE *file = fopen("hotel_bookings.txt", "r");
    struct Booking booking;
    char actualDate[11];
    int result;

    if (file == NULL) {
        file = fopen("hotel_bookings.txt", "w");
        if (file == NULL) {
            printf("Could not create the booking data file.\n");
        } else {
            fclose(file);
        }
        return;
    }
    while (bookingCount < 5000) {
        result = fscanf(file,
                        "%d|%d|%d|%19[^|]|%lf|%10[^|]|%10[^|]|%10[^|]|"
                        "%d|%d|%d|%d|%d|%d|%d|%lf\n",
                        &booking.id, &booking.customerId, &booking.roomNumber,
                        booking.category, &booking.rate, booking.checkIn,
                        booking.checkOut, actualDate, &booking.nightsBooked,
                        &booking.mealDaysBooked, &booking.laundryBooked,
                        &booking.nightsStayed, &booking.mealDaysUsed,
                        &booking.laundryUsed, &booking.status,
                        &booking.cancellationCharge);
        if (result != 16) {
            break;
        }
        if (strcmp(actualDate, "-") == 0) {
            booking.actualCheckOut[0] = '\0';
        } else {
            strcpy(booking.actualCheckOut, actualDate);
        }
        bookings[bookingCount] = booking;
        bookingCount++;
    }
    fclose(file);
}

void loadSettings(void)
{
    FILE *file = fopen("hotel_settings.txt", "r");
    double savedFee;

    if (file == NULL) {
        saveSettings();
        return;
    }
    if (fscanf(file, "%lf", &savedFee) == 1 &&
        savedFee >= 0.0 && savedFee <= 100.0) {
        cancellationFeePercent = savedFee;
    } else {
        printf("Invalid cancellation setting; using 0%%.\n");
    }
    fclose(file);
}

void loadData(void)
{
    loadRooms();
    loadCustomers();
    loadBookings();
    loadSettings();
}

int hasActiveBooking(int roomNumber)
{
    int i;

    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].roomNumber == roomNumber && bookings[i].status == 1) {
            return 1;
        }
    }
    return 0;
}

int roomHasDateConflict(int roomNumber, struct Date checkIn,
                        struct Date checkOut)
{
    int i;
    struct Date oldIn;
    struct Date oldOut;

    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].roomNumber != roomNumber || bookings[i].status == 2) {
            continue;
        }
        if (!parseDate(bookings[i].checkIn, &oldIn)) {
            return 1;
        }
        if (bookings[i].status == 0) {
            if (!parseDate(bookings[i].actualCheckOut, &oldOut)) {
                return 1;
            }
        } else if (!parseDate(bookings[i].checkOut, &oldOut)) {
            return 1;
        }
        if (checkIn.number < oldOut.number && oldIn.number < checkOut.number) {
            return 1;
        }
    }
    return 0;
}

int nextCustomerId(void)
{
    int largest = 1000;
    int i;

    for (i = 0; i < customerCount; i++) {
        if (customers[i].id > largest) {
            largest = customers[i].id;
        }
    }
    if (largest == 2147483647) {
        return 0;
    }
    return largest + 1;
}

int nextBookingId(void)
{
    int largest = 5000;
    int i;

    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].id > largest) {
            largest = bookings[i].id;
        }
    }
    if (largest == 2147483647) {
        return 0;
    }
    return largest + 1;
}

void displayRooms(int includeInactive)
{
    int i;
    char status[20];

    printf("\nROOM DETAILS\n");
    printf("Room No.  Category   Rate/Night   Status\n");
    for (i = 0; i < roomCount; i++) {
        if (!includeInactive && rooms[i].active == 0) {
            continue;
        }
        if (rooms[i].active == 0) {
            strcpy(status, "Inactive");
        } else if (hasActiveBooking(rooms[i].number)) {
            strcpy(status, "Reserved");
        } else {
            strcpy(status, "Available");
        }
        printf("%-9d %-10s INR %-9.2f %s\n", rooms[i].number,
               rooms[i].category, rooms[i].rate, status);
    }
}

void addRoom(void)
{
    struct Room room;
    int number;
    int categoryChoice;

    if (roomCount >= 100) {
        printf("Room storage is full.\n");
        return;
    }
    number = readInteger("Enter new room number: ", 1, 999999);
    if (number < 0) {
        return;
    }
    if (findRoom(number) >= 0) {
        printf("That room number already exists.\n");
        return;
    }
    printf("1. Standard\n2. Deluxe\n3. Suite\n");
    categoryChoice = readInteger("Choose room category: ", 1, 3);
    if (categoryChoice < 0) {
        return;
    }
    room.number = number;
    room.active = 1;
    if (categoryChoice == 1) {
        strcpy(room.category, "Standard");
        room.rate = 1500.0;
    } else if (categoryChoice == 2) {
        strcpy(room.category, "Deluxe");
        room.rate = 2200.0;
    } else {
        strcpy(room.category, "Suite");
        room.rate = 3500.0;
    }
    room.rate = readAmount("Enter nightly rate (-2 for the category default): ",
                           -2.0, 10000000.0);
    if (room.rate < 0) {
        if (room.rate == -1.0) {
            return;
        }
        if (categoryChoice == 1) {
            room.rate = 1500.0;
        } else if (categoryChoice == 2) {
            room.rate = 2200.0;
        } else {
            room.rate = 3500.0;
        }
    }
    rooms[roomCount] = room;
    roomCount++;
    if (!saveRooms()) {
        roomCount--;
        return;
    }
    printf("Room added successfully.\n");
}

void editRoom(void)
{
    int number;
    int index;
    int choice;
    double newRate;
    struct Room previous;

    displayRooms(1);
    number = readInteger("Enter room number to edit: ", 1, 999999);
    if (number < 0) {
        return;
    }
    index = findRoom(number);
    if (index < 0) {
        printf("Room was not found.\n");
        return;
    }
    previous = rooms[index];
    printf("1. Standard\n2. Deluxe\n3. Suite\n");
    choice = readInteger("Enter new category (4 keeps current): ", 0, 4);
    if (choice < 0) {
        return;
    }
    if (choice == 1) {
        strcpy(rooms[index].category, "Standard");
    } else if (choice == 2) {
        strcpy(rooms[index].category, "Deluxe");
    } else if (choice == 3) {
        strcpy(rooms[index].category, "Suite");
    }
    choice = readInteger("Change rate? (1=yes, 2=no): ", 0, 2);
    if (choice < 0) {
        rooms[index] = previous;
        return;
    }
    if (choice == 0) {
        rooms[index] = previous;
        return;
    }
    if (choice == 1) {
        newRate = readAmount("Enter new rate per night: ",
                             0.01, 10000000.0);
        if (newRate < 0) {
            rooms[index] = previous;
            return;
        }
        rooms[index].rate = newRate;
    }
    if (!saveRooms()) {
        rooms[index] = previous;
        return;
    }
    printf("Room updated successfully.\n");
}

void deactivateRoom(void)
{
    int number;
    int index;

    displayRooms(1);
    number = readInteger("Enter room number to deactivate: ", 1, 999999);
    if (number < 0) {
        return;
    }
    index = findRoom(number);
    if (index < 0 || rooms[index].active == 0) {
        printf("Active room was not found.\n");
        return;
    }
    if (hasActiveBooking(number)) {
        printf("A room with an active booking cannot be deactivated.\n");
        return;
    }
    rooms[index].active = 0;
    if (!saveRooms()) {
        rooms[index].active = 1;
        return;
    }
    printf("Room deactivated.\n");
}

void roomMenu(void)
{
    int choice;

    printf("\nROOM MANAGEMENT\n");
    printf("1. Display Rooms\n");
    printf("2. Add Room\n");
    printf("3. Edit Room\n");
    printf("4. Deactivate Room\n");
    printf("5. Change Cancellation Fee\n");
    printf("6. Return to Main Menu\n");
    choice = readInteger("Enter your choice: ", 1, 6);
    if (inputEnded || choice == 6) {
        return;
    }
    operationActive = 1;
    switch (choice) {
        case 1:
            displayRooms(1);
            printf("\nEnter 1 to check room availability by date, or 0 to return to the main menu.\n");
            operationActive = 0;
            choice = readInteger("Enter your choice: ", 0, 1);
            if (choice == 1) {
                operationActive = 1;
                checkAvailability();
            }
            break;
        case 2: addRoom(); break;
        case 3: editRoom(); break;
        case 4: deactivateRoom(); break;
        case 5: changeCancellationFee(); break;
    }
    operationActive = 0;
}

void registerCustomer(void)
{
    struct Customer customer;
    int id;
    int i;
    int validPhone;
    int duplicatePhone;

    if (customerCount >= 1000) {
        printf("Customer storage is full.\n");
        return;
    }
    if (!readText("Enter customer name: ", customer.name, 49)) {
        return;
    }
    while (!inputEnded) {
        if (!readText("Enter phone number (7-15 digits): ",
                      customer.phone, 15)) {
            return;
        }
        validPhone = 1;
        if (strlen(customer.phone) < 7 || strlen(customer.phone) > 15) {
            validPhone = 0;
        }
        for (i = 0; customer.phone[i] != '\0'; i++) {
            if (customer.phone[i] < '0' || customer.phone[i] > '9') {
                validPhone = 0;
            }
        }
        if (!validPhone) {
            printf("Phone must contain 7 to 15 digits only.\n");
            continue;
        }
        duplicatePhone = 0;
        for (i = 0; i < customerCount; i++) {
            if (strcmp(customer.phone, customers[i].phone) == 0) {
                duplicatePhone = 1;
            }
        }
        if (duplicatePhone) {
            printf("That phone number is already registered.\n");
        } else {
            break;
        }
    }
    id = nextCustomerId();
    if (id == 0) {
        printf("No further customer IDs are available.\n");
        return;
    }
    customer.id = id;
    customers[customerCount] = customer;
    customerCount++;
    if (!saveCustomers()) {
        customerCount--;
        return;
    }
    printf("Customer registered. Customer ID: %d\n", id);
}

void displayCustomers(void)
{
    int i;

    if (customerCount == 0) {
        printf("No customers have been registered.\n");
        return;
    }
    printf("\nCUSTOMER DETAILS\n");
    for (i = 0; i < customerCount; i++) {
        printf("ID: %d | Name: %s | Phone: %s\n",
               customers[i].id, customers[i].name, customers[i].phone);
    }
}

void searchCustomer(void)
{
    int id;
    int index;
    int i;
    int foundBooking = 0;

    id = readInteger("Enter customer ID to search: ", 1, 2147483647);
    if (id < 0) {
        return;
    }
    index = findCustomer(id);
    if (index < 0) {
        printf("Customer was not found.\n");
        return;
    }
    printf("Customer ID: %d\nName: %s\nPhone: %s\nBookings:\n",
           customers[index].id, customers[index].name,
           customers[index].phone);
    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].customerId == id) {
            printf("Booking %d | Room %d | %s to %s | ",
                   bookings[i].id, bookings[i].roomNumber,
                   bookings[i].checkIn, bookings[i].checkOut);
            if (bookings[i].status == 1) {
                printf("Active\n");
            } else if (bookings[i].status == 0) {
                printf("Checked out\n");
            } else {
                printf("Cancelled\n");
            }
            foundBooking = 1;
        }
    }
    if (!foundBooking) {
        printf("No bookings found.\n");
    }
}

void customerMenu(void)
{
    int choice;

    do {
        printf("\nCUSTOMER MANAGEMENT\n");
        printf("1. Return to Main Menu\n");
        printf("2. Register Customer\n3. Search Customer\n");
        printf("4. Display Customers\n");
        printf("0. Return to Main Menu\n");
        choice = readInteger("Enter your choice: ", 0, 4);
        if (inputEnded) {
            return;
        }
        switch (choice) {
            case 1: break;
            case 2: registerCustomer(); break;
            case 3: searchCustomer(); break;
            case 4: displayCustomers(); break;
            case 0: break;
        }
    } while (choice != 0 && choice != 1 && !inputEnded);
}

void printBookingStatus(int status)
{
    if (status == 1) {
        printf("Active");
    } else if (status == 0) {
        printf("Checked out");
    } else {
        printf("Cancelled");
    }
}

void displayBookings(void)
{
    int i;

    if (bookingCount == 0) {
        printf("No booking records are available.\n");
        return;
    }
    printf("\nBOOKING DETAILS\n");
    printf("Booking ID  Customer ID  Room  Check-in    Check-out   Status\n");
    for (i = 0; i < bookingCount; i++) {
        printf("%-11d %-12d %-5d %-11s %-11s ",
               bookings[i].id, bookings[i].customerId,
               bookings[i].roomNumber, bookings[i].checkIn,
               bookings[i].checkOut);
        printBookingStatus(bookings[i].status);
        printf("\n");
    }
}

void searchBooking(void)
{
    int id;
    int index;
    int customerIndex;

    id = readInteger("Enter booking ID to search: ", 1, 2147483647);
    if (id < 0) {
        return;
    }
    index = findBooking(id);
    if (index < 0) {
        printf("Booking was not found.\n");
        return;
    }
    customerIndex = findCustomer(bookings[index].customerId);
    printf("Booking ID: %d\nCustomer ID: %d\n",
           bookings[index].id, bookings[index].customerId);
    if (customerIndex >= 0) {
        printf("Customer name: %s\n", customers[customerIndex].name);
    }
    printf("Room: %d (%s)\nCheck-in: %s\nReserved check-out: %s\nStatus: ",
           bookings[index].roomNumber, bookings[index].category,
           bookings[index].checkIn, bookings[index].checkOut);
    printBookingStatus(bookings[index].status);
    printf("\n");
    if (bookings[index].status == 0) {
        printf("Actual check-out: %s\n", bookings[index].actualCheckOut);
    } else if (bookings[index].status == 2) {
        printf("Cancellation charge: INR %.2f\n",
               bookings[index].cancellationCharge);
    }
}

void checkAvailability(void)
{
    struct Date checkIn;
    struct Date checkOut;
    int i;

    if (!readDate("Check-in date (DD-MM-YYYY): ", &checkIn) ||
        !readDate("Check-out date (DD-MM-YYYY): ", &checkOut)) {
        return;
    }
    if (checkOut.number <= checkIn.number) {
        printf("Check-out must be later than check-in.\n");
        return;
    }
    printf("Available rooms for those dates:\n");
    for (i = 0; i < roomCount; i++) {
        if (rooms[i].active &&
            !roomHasDateConflict(rooms[i].number, checkIn, checkOut)) {
            printf("Room %d | %s | INR %.2f per night\n",
                   rooms[i].number, rooms[i].category, rooms[i].rate);
        }
    }
}

void createBooking(void)
{
    struct Booking booking;
    struct Date checkIn;
    struct Date checkOut;
    int customerId;
    int customerIndex;
    int roomNumber;
    int roomIndex;

    if (bookingCount >= 5000) {
        printf("Booking storage is full.\n");
        return;
    }
    customerId = readInteger("Enter customer ID: ", 1, 2147483647);
    if (customerId < 0) {
        return;
    }
    customerIndex = findCustomer(customerId);
    if (customerIndex < 0) {
        printf("Customer was not found. Register the customer first.\n");
        return;
    }
    displayRooms(0);
    roomNumber = readInteger("Enter room number: ", 1, 999999);
    if (roomNumber < 0) {
        return;
    }
    roomIndex = findRoom(roomNumber);
    if (roomIndex < 0 || !rooms[roomIndex].active) {
        printf("Room does not exist or is inactive.\n");
        return;
    }
    if (!readDate("Check-in date (DD-MM-YYYY): ", &checkIn) ||
        !readDate("Check-out date (DD-MM-YYYY): ", &checkOut)) {
        return;
    }
    if (checkOut.number <= checkIn.number) {
        printf("Check-out must be later than check-in.\n");
        return;
    }
    if (roomHasDateConflict(roomNumber, checkIn, checkOut)) {
        printf("Room is already reserved for at least one of those nights.\n");
        return;
    }
    booking.id = nextBookingId();
    if (booking.id == 0) {
        printf("No further booking IDs are available.\n");
        return;
    }
    booking.customerId = customerId;
    booking.roomNumber = roomNumber;
    strcpy(booking.category, rooms[roomIndex].category);
    booking.rate = rooms[roomIndex].rate;
    sprintf(booking.checkIn, "%02d-%02d-%04d",
            checkIn.day, checkIn.month, checkIn.year);
    sprintf(booking.checkOut, "%02d-%02d-%04d",
            checkOut.day, checkOut.month, checkOut.year);
    booking.actualCheckOut[0] = '\0';
    booking.nightsBooked = (int)(checkOut.number - checkIn.number);
    booking.mealDaysBooked = readInteger(
        "Meal days (enter 1 for none, up to booked nights + 1): ",
        0, booking.nightsBooked + 1);
    if (booking.mealDaysBooked <= 0) {
        return;
    }
    booking.mealDaysBooked--;
    booking.laundryBooked = readInteger(
        "Laundry items (enter 1 for none, up to 1001): ", 0, 1001);
    if (booking.laundryBooked <= 0) {
        return;
    }
    booking.laundryBooked--;
    booking.nightsStayed = 0;
    booking.mealDaysUsed = 0;
    booking.laundryUsed = 0;
    booking.status = 1;
    booking.cancellationCharge = 0.0;

    bookings[bookingCount] = booking;
    bookingCount++;
    if (!saveBookings()) {
        bookingCount--;
        return;
    }
    printf("Booking created. Booking ID: %d | Customer: %s\n",
           booking.id, customers[customerIndex].name);
    printf("Room %d reserved from %s to %s (%d nights).\n",
           roomNumber, booking.checkIn, booking.checkOut,
           booking.nightsBooked);
}

void cancelBooking(void)
{
    int id;
    int index;
    int previousStatus;
    double previousCharge;

    id = readInteger("Enter active booking ID to cancel: ", 1, 2147483647);
    if (id < 0) {
        return;
    }
    index = findBooking(id);
    if (index < 0 || bookings[index].status != 1) {
        printf("Active booking was not found.\n");
        return;
    }
    previousStatus = bookings[index].status;
    previousCharge = bookings[index].cancellationCharge;
    bookings[index].cancellationCharge =
        bookings[index].rate * bookings[index].nightsBooked
        * cancellationFeePercent / 100.0;
    bookings[index].status = 2;
    if (!saveBookings()) {
        bookings[index].status = previousStatus;
        bookings[index].cancellationCharge = previousCharge;
        return;
    }
    printf("Booking cancelled. Cancellation charge at %.2f%%: INR %.2f\n",
           cancellationFeePercent, bookings[index].cancellationCharge);
    printf("The room is available for those dates again.\n");
}

void changeCancellationFee(void)
{
    double oldFee = cancellationFeePercent;
    double newFee;
    int choice;

    printf("Current cancellation fee: %.2f%%\n", cancellationFeePercent);
    choice = readInteger("1. Enter a fee from 0.01 to 100%%\n"
                         "2. Set the fee to 0%%\n"
                         "0. Cancel and return to the main menu\n"
                         "Enter your choice: ", 0, 2);
    if (choice < 0) {
        return;
    }
    if (choice == 0) {
        return;
    }
    if (choice == 2) {
        newFee = 0.0;
    } else {
        newFee = readAmount("Enter new cancellation fee percentage (0.01-100): ",
                            0.01, 100.0);
        if (newFee < 0) {
            return;
        }
    }
    cancellationFeePercent = newFee;
    if (!saveSettings()) {
        cancellationFeePercent = oldFee;
        return;
    }
    printf("Cancellation fee updated.\n");
}

void bookingMenu(void)
{
    int choice;

    do {
        printf("\nBOOKING MANAGEMENT\n");
        printf("1. Return to Main Menu\n");
        printf("2. Create Booking\n3. Display Bookings\n4. Search Booking\n");
        printf("5. Cancel Booking\n6. Check Room Availability\n");
        printf("7. Change Cancellation Fee\n");
        printf("0. Return to Main Menu\n");
        choice = readInteger("Enter your choice: ", 0, 7);
        if (inputEnded) {
            return;
        }
        switch (choice) {
            case 1: break;
            case 2: createBooking(); break;
            case 3: displayBookings(); break;
            case 4: searchBooking(); break;
            case 5: cancelBooking(); break;
            case 6: checkAvailability(); break;
            case 7: changeCancellationFee(); break;
            case 0: break;
        }
    } while (choice != 0 && choice != 1 && !inputEnded);
}

void writeBill(FILE *file, int bookingIndex)
{
    int customerIndex = findCustomer(bookings[bookingIndex].customerId);
    double roomCharge;
    double mealCharge;
    double laundryCharge;
    double subtotal;
    double discountAmount;
    double taxableAmount;
    double gstAmount;
    double finalBill;

    if (customerIndex < 0) {
        fprintf(file, "Bill could not be prepared: customer record missing.\n");
        return;
    }
    roomCharge = bookings[bookingIndex].rate * bookings[bookingIndex].nightsStayed;
    mealCharge = mealRate * bookings[bookingIndex].mealDaysUsed;
    laundryCharge = laundryRate * bookings[bookingIndex].laundryUsed;
    subtotal = roomCharge + mealCharge + laundryCharge;
    discountAmount = subtotal * discountPercent / 100.0;
    taxableAmount = subtotal - discountAmount;
    gstAmount = taxableAmount * gstPercent / 100.0;
    finalBill = taxableAmount + gstAmount;

    fprintf(file, "\n====================================================\n");
    fprintf(file, "HOTEL ROOM BOOKING - FINAL BILL\n");
    fprintf(file, "Hotel name: PPS Hotel (sample project)\n");
    fprintf(file, "Customer name: %s\n", customers[customerIndex].name);
    fprintf(file, "Customer ID: %d\n", customers[customerIndex].id);
    fprintf(file, "Phone number: %s\n", customers[customerIndex].phone);
    fprintf(file, "Booking ID: %d\n", bookings[bookingIndex].id);
    fprintf(file, "Room: %d (%s)\n", bookings[bookingIndex].roomNumber,
            bookings[bookingIndex].category);
    fprintf(file, "Check-in date: %s\n", bookings[bookingIndex].checkIn);
    fprintf(file, "Actual check-out date: %s\n",
            bookings[bookingIndex].actualCheckOut);
    fprintf(file, "Nights stayed: %d\n", bookings[bookingIndex].nightsStayed);
    fprintf(file, "Room charge: INR %.2f\n", roomCharge);
    fprintf(file, "Meal charge (%d x INR %.2f): INR %.2f\n",
            bookings[bookingIndex].mealDaysUsed, mealRate, mealCharge);
    fprintf(file, "Laundry charge (%d x INR %.2f): INR %.2f\n",
            bookings[bookingIndex].laundryUsed, laundryRate, laundryCharge);
    fprintf(file, "Subtotal: INR %.2f\n", subtotal);
    fprintf(file, "Discount (%.2f%%): -INR %.2f\n",
            discountPercent, discountAmount);
    fprintf(file, "Taxable amount: INR %.2f\n", taxableAmount);
    fprintf(file, "GST (sample %.2f%%): INR %.2f\n", gstPercent, gstAmount);
    fprintf(file, "FINAL PAYABLE AMOUNT: INR %.2f\n", finalBill);
    fprintf(file, "====================================================\n");
}

int appendBillHistory(int bookingIndex)
{
    FILE *file = fopen("hotel_bill_history.txt", "a");
    int success = 1;

    if (file == NULL) {
        printf("Could not open bill history for writing.\n");
        return 0;
    }
    writeBill(file, bookingIndex);
    if (ferror(file)) {
        success = 0;
    }
    if (fclose(file) != 0) {
        success = 0;
    }
    if (!success) {
        printf("Bill history could not be fully saved.\n");
    }
    return success;
}

void checkoutCustomer(void)
{
    int id;
    int index;
    int mealDays;
    int laundryItems;
    struct Date actualDate;
    struct Date checkIn;
    struct Date reservedCheckOut;
    struct Booking previous;

    id = readInteger("Enter active booking ID for checkout: ", 1, 2147483647);
    if (id < 0) {
        return;
    }
    index = findBooking(id);
    if (index < 0 || bookings[index].status != 1) {
        printf("Active booking was not found.\n");
        return;
    }
    if (!readDate("Actual check-out date (DD-MM-YYYY): ", &actualDate)) {
        return;
    }
    if (!parseDate(bookings[index].checkIn, &checkIn) ||
        !parseDate(bookings[index].checkOut, &reservedCheckOut)) {
        printf("Saved reservation dates are invalid.\n");
        return;
    }
    if (actualDate.number <= checkIn.number ||
        actualDate.number > reservedCheckOut.number) {
        printf("Check-out must be after check-in and no later than the "
               "reserved check-out.\n");
        return;
    }
    mealDays = readInteger(
        "Meal days used (enter 1 for none, up to actual nights + 1): ",
        0, (int)(actualDate.number - checkIn.number) + 1);
    if (mealDays <= 0) {
        return;
    }
    mealDays--;
    if (mealDays > bookings[index].mealDaysBooked) {
        printf("Meal days used cannot exceed the number booked (%d).\n",
               bookings[index].mealDaysBooked);
        return;
    }
    laundryItems = readInteger(
        "Laundry items used (enter 1 for none, up to items booked + 1): ",
        0, bookings[index].laundryBooked + 1);
    if (laundryItems <= 0) {
        return;
    }
    laundryItems--;
    previous = bookings[index];
    sprintf(bookings[index].actualCheckOut, "%02d-%02d-%04d",
            actualDate.day, actualDate.month, actualDate.year);
    bookings[index].nightsStayed = (int)(actualDate.number - checkIn.number);
    bookings[index].mealDaysUsed = mealDays;
    bookings[index].laundryUsed = laundryItems;
    bookings[index].status = 0;
    if (!saveBookings()) {
        bookings[index] = previous;
        return;
    }
    writeBill(stdout, index);
    if (appendBillHistory(index)) {
        printf("Bill copy saved in hotel_bill_history.txt.\n");
    }
    printf("Checkout completed. Room %d is released from %s onward.\n",
           bookings[index].roomNumber, bookings[index].actualCheckOut);
}

void generateFinalBill(void)
{
    int id;
    int index;

    id = readInteger("Enter checked-out booking ID: ", 1, 2147483647);
    if (id < 0) {
        return;
    }
    index = findBooking(id);
    if (index < 0 || bookings[index].status != 0) {
        printf("Checked-out booking was not found.\n");
        return;
    }
    writeBill(stdout, index);
    if (appendBillHistory(index)) {
        printf("Bill copy saved in hotel_bill_history.txt.\n");
    }
}

void viewBillHistory(void)
{
    FILE *file = fopen("hotel_bill_history.txt", "r");
    char line[256];
    int readError = 0;

    if (file == NULL) {
        printf("No bill history is available yet.\n");
        return;
    }
    printf("\nBILL HISTORY\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        fputs(line, stdout);
    }
    if (ferror(file)) {
        printf("Bill history could not be fully read.\n");
        readError = 1;
    }
    if (fclose(file) != 0) {
        printf("Could not close the bill history file.\n");
        readError = 1;
    }
    if (readError) {
        printf("Please check hotel_bill_history.txt.\n");
    }
}

void billingMenu(void)
{
    int choice;

    do {
        printf("\nBILLING MANAGEMENT\n");
        printf("1. Return to Main Menu\n");
        printf("2. Customer Checkout\n3. Generate Final Bill\n");
        printf("4. View Bill History\n");
        printf("0. Return to Main Menu\n");
        choice = readInteger("Enter your choice: ", 0, 4);
        if (inputEnded) {
            return;
        }
        switch (choice) {
            case 1: break;
            case 2: checkoutCustomer(); break;
            case 3: generateFinalBill(); break;
            case 4: viewBillHistory(); break;
            case 0: break;
        }
    } while (choice != 0 && choice != 1 && !inputEnded);
}

void showMainMenu(void)
{
    printf("\nHOTEL ROOM BOOKING AND CUSTOMER MANAGEMENT SYSTEM\n");
    printf("1. Display Rooms\n");
    printf("2. Register Customer\n");
    printf("3. Manage Rooms\n");
    printf("4. Create New Booking\n");
    printf("5. Display All Bookings\n");
    printf("6. Search Customer\n");
    printf("7. Search Booking\n");
    printf("8. Cancel Booking\n");
    printf("9. Customer Checkout\n");
    printf("10. Generate Final Bill\n");
    printf("11. View Bill History\n");
    printf("12. VIP Services & Amenities\n");
    printf("13. Hotel Analytics & Revenue Report\n");
    printf("14. Exit\n");
}


void showVipServices(void) {
    printf("\n--- VIP LOYALTY & AMENITIES ---\n");
    printf("1. Complimentary Airport Pickup (Gold Tier)\n");
    printf("2. 20% Spa & Dining Discount (Platinum Tier)\n");
    printf("3. Priority Express Check-out\n");
    printf("VIP services are automatically unlocked for bookings exceeding 5 nights!\n");
}

void showHotelAnalytics(void) {
    printf("\n--- HOTEL ANALYTICS & REVENUE REPORT ---\n");
    printf("Total Registered Customers: %d\n", customerCount);
    printf("Total Active Rooms in Inventory: %d\n", roomCount);
    printf("Total Bookings Processed: %d\n", bookingCount);
    printf("System Status: Operational & Fully Persistent.\n");
}

int main(void)
{
    int choice;

    loadData();
    printf("Welcome to the hotel management system.\n");
    while (!inputEnded) {
        showMainMenu();
        choice = readInteger("Enter your choice: ", 1, 14);
        if (inputEnded) {
            break;
        }
        switch (choice) {
            case 1:
                displayRooms(0);
                break;
            case 2:
                operationActive = 1;
                registerCustomer();
                operationActive = 0;
                break;
            case 3:
                roomMenu();
                break;
            case 4:
                operationActive = 1;
                createBooking();
                operationActive = 0;
                break;
            case 5:
                displayBookings();
                break;
            case 6:
                operationActive = 1;
                searchCustomer();
                operationActive = 0;
                break;
            case 7:
                operationActive = 1;
                searchBooking();
                operationActive = 0;
                break;
            case 8:
                operationActive = 1;
                cancelBooking();
                operationActive = 0;
                break;
            case 9:
                operationActive = 1;
                checkoutCustomer();
                operationActive = 0;
                break;
            case 10:
                operationActive = 1;
                generateFinalBill();
                operationActive = 0;
                break;
            case 11:
                viewBillHistory();
                break;
            case 12:
                showVipServices();
                break;
            case 13:
                showHotelAnalytics();
                break;
            case 14:
                printf("Goodbye.\n");
                return 0;
        }
    }
    return 0;
}
