#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#define clear() printf("\033[H\033[J")
typedef struct {
  char studentID[10];
  char lastName[50];
  char firstName[50];
  char sex;
  int age;
  char course[20];
  float GWA;
} Student;

int capacity = 0;
bool ascending = true;
Student *studentList;
int recordCount = 0;
FILE *filePtr;

static struct termios old, current;

char getch() {
  char ch;
  tcgetattr(0, &old);
  current = old;
  current.c_lflag &= ~ICANON;
  current.c_lflag &= ~ECHO;
  tcsetattr(0, TCSANOW, &current);
  ch = getchar();
  tcsetattr(0, TCSANOW, &old);
  return ch;
}

void loadRecords() {
  filePtr = fopen("students.csv", "r");
  char str[100];
  char *endPtr;
  int x = 0;
  while (fgets(str, 100, filePtr) != NULL) {
    recordCount++;
    studentList = realloc(studentList, recordCount * sizeof(Student));
    char *token = strtok(str, ",");
    strcpy(studentList[x].studentID, token);
    token = strtok(NULL, ",");
    strcpy(studentList[x].lastName, token);
    token = strtok(NULL, ",");
    strcpy(studentList[x].firstName, token);
    token = strtok(NULL, ",");
    studentList[x].sex = *token;
    token = strtok(NULL, ",");
    studentList[x].age = (int)strtol(token, &endPtr, 10);
    token = strtok(NULL, ",");
    strcpy(studentList[x].course, token);
    token = strtok(NULL, "\n");
    studentList[x].GWA = (float)strtol(token, &endPtr, 10);
    token = NULL;
    x++;
  }
  fclose(filePtr);
}

void sortRecords();

void displayAllRecords() {
  for (int i = 0; i < recordCount; i++) {
    printf("%s ", studentList[i].studentID);
    printf("%s ", studentList[i].lastName);
    printf("%s ", studentList[i].firstName);
    printf("%c ", studentList[i].sex);
    printf("%d ", studentList[i].age);
    printf("%s ", studentList[i].course);
    printf("%f ", studentList[i].GWA);
    printf("\n");
  }
  printf("Press 1 to sort in %s, Press any other key to "
         "continue\n",
         ascending ? "ascending" : "descending");
  char input = getch();
  switch (input) {
  case '1':
    clear();
    sortRecords();
    break;
  }
}

void sortRecords() {
  // Bubble sort
  for (int i = 0; i < recordCount - 1; i++) {
    for (int j = 0; j < recordCount - 1; j++) {
      if (ascending) {
        if (studentList[j + 1].GWA < studentList[j].GWA) {
          Student temp = studentList[j + 1];
          studentList[j + 1] = studentList[j];
          studentList[j] = temp;
        }
      } else {
        if (studentList[j + 1].GWA > studentList[j].GWA) {
          Student temp = studentList[j + 1];
          studentList[j + 1] = studentList[j];
          studentList[j] = temp;
        }
      }
    }
  }
  ascending = !ascending;
  displayAllRecords();
}

void searchRecord() {
  char searchQuery[100];
  printf("Enter student ID: ");
  scanf("%s", searchQuery);
  bool hasFound = false;
  while (getchar() != '\n')
    ;
  for (int i = 0; i < recordCount; i++) {
    if (strcmp(studentList[i].studentID, searchQuery) == 0) {
      hasFound = true;
      printf("%s ", studentList[i].studentID);
      printf("%s ", studentList[i].lastName);
      printf("%s ", studentList[i].firstName);
      printf("%c ", studentList[i].sex);
      printf("%d ", studentList[i].age);
      printf("%s ", studentList[i].course);
      printf("%f ", studentList[i].GWA);
      printf("\n");
    }
  }
  if (!hasFound) {
    printf("No student has been found\n");
  }
  printf("Press 1 to search another student, Press any other key to continue");
  char input = getch();
  switch (input) {
  case '1':
    clear();
    searchRecord();
    break;
  }
}

void editRecord() {}

void addStudent() {}

void deleteRecord() {}

void summarizeRecords() {}

void saveRecords() {
  // filePtr = fopen("students.csv", "w");
  // for (int i = 0; i < recordCount; i++) {
  //   fprintf(filePtr, "%c", studentList[i].studentID);
  // }
}

int main() {
  loadRecords();
  clear();
  bool running = true;
  while (running) {
    printf("Welcome to the Studet Records Management System\n(1) Display all "
           "records\n(2) Search "
           "record\n(3) Edit"
           " record\n(4) Add student\n(5) Delete record\n(6) Summarize "
           "records\n(7) Save records\n(8) Exit\n");
    char input = getch();
    clear();
    switch (input) {
    case '1':
      displayAllRecords();
      break;
    case '2':
      searchRecord();
      break;
    case '3':
      editRecord();
      break;
    case '4':
      addStudent();
      break;
    case '5':
      deleteRecord();
      break;
    case '6':
      summarizeRecords();
      break;
    case '7':
      saveRecords();
      break;
    case '9':
      running = false;
      break;
    default:
      printf("Wrong input");
    }
    clear();
  }
  free(studentList);
}
