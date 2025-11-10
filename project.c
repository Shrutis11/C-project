#include <stdio.h>
#include <string.h>
#define MAX 50
struct student {
    int id;
    char name[50];
    int room_no;
    float mess_bill;
    int allotted;
};
struct student s[MAX];
int count = 0;
void preloadData() {
    struct student temp[] = {
        {101, "Chirag", 201, 1200.50, 1},
        {102, "Shruti", 202, 1800.75, 1},
        {103, "Ayush", 203, 900.00, 1},
        {104, "Rahul", 0, 0, 0}
    };
    for (int i = 0; i < 4; i++) {
        s[i] = temp[i];
    }
    count = 4;
}
int findStudentById(int id) {
    for (int i = 0; i < count; i++) {
        if (s[i].id == id)
            return i;
    }
    return -1;
}
void addStudent() {
    printf("\nEnter ID: ");
    scanf("%d", &s[count].id);
    printf("Enter Name: ");
    scanf(" %[^\n]", s[count].name);
    s[count].room_no = 0;
    s[count].mess_bill = 0;
    s[count].allotted = 0;
    count++;
    printf("Student Added Successfully!\n");
}
void allotRoom() {
    int id, room;
    printf("\nEnter Student ID: ");
    scanf("%d", &id);
    int index = findStudentById(id);
    if (index == -1) {
        printf("Student Not Found!\n");
        return;
    }

    if (s[index].allotted == 1) {
        printf("Room Already Allotted!\n");
        return;
    }

    printf("Enter Room Number: ");
    scanf("%d", &room);

    s[index].room_no = room;
    s[index].allotted = 1;

    printf("Room %d Allotted to %s\n", room, s[index].name);
}
void addMessBill() {
    int id;
    float amount;
    printf("\nEnter Student ID: ");
    scanf("%d", &id);
    int index = findStudentById(id);
    if (index == -1) {
        printf("Student Not Found!\n");
        return;
    }
    printf("Enter Mess Bill Amount: ");
    scanf("%f", &amount);
    s[index].mess_bill += amount;
    printf("Mess Bill Updated!\n");
}
void generateBill() {
    int id;
    const float room_rent = 3000;
    printf("\nEnter Student ID: ");
    scanf("%d", &id);
    int index = findStudentById(id);
    if (index == -1) {
        printf("Student Not Found!\n");
        return;
    }
    float total = room_rent + s[index].mess_bill;
    printf("\n------ STUDENT BILL ------\n");
    printf("Name       : %s\n", s[index].name);
    printf("Room No    : %d\n", s[index].room_no);
    printf("Room Rent  : %.2f\n", room_rent);
    printf("Mess Bill  : %.2f\n", s[index].mess_bill);
    printf("Total Bill : %.2f\n", total);
    printf("--------------------------\n");
}
void displayAll() {
    if (count == 0) {
        printf("\nNo Records Found!\n");
        return;
    }
    printf("\n------- STUDENT RECORDS -------\n");
    for (int i = 0; i < count; i++) {
        printf("%d) ID: %d | Name: %s | Room: %d | Mess Bill: %.2f\n",
               i + 1, s[i].id, s[i].name, s[i].room_no, s[i].mess_bill);
    }
    printf("--------------------------------\n");
}
int main() {
    int choice;
    preloadData();
    while (1) {
        printf("\n===== HOSTEL MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Allot Room\n");
        printf("3. Add Mess Bill\n");
        printf("4. Generate Student Bill\n");
        printf("5. Display All Records\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addStudent(); break;
            case 2: allotRoom(); break;
            case 3: addMessBill(); break;
            case 4: generateBill(); break;
            case 5: displayAll(); break;
            case 6: 
                printf("Exiting... Thank You!\n");
                return 0;
            default: 
                printf("Invalid Choice! Try Again.\n");
        }
    }
}
