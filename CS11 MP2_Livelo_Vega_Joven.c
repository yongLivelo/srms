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

enum sortProperty {
  GWA,
  LASTNAME,
};
bool ascendingGWA = false;
bool ascendingLastName = false;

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
  if (filePtr == NULL) {
    perror("'students.csv' not found \n");
  }

  while (!feof(filePtr)) {
    char ch = fgetc(filePtr);
    if (ch == '\n') {
      recordCount++;
    }
  }

  studentList = calloc(recordCount, sizeof(Student));
  if (studentList == NULL) {
    perror("Memory not allocated");
  }

  fclose(filePtr);
  filePtr = fopen("students.csv", "r");
  if (filePtr == NULL) {
    printf("'students.csv' not found \n");
  }
  char str[50];
  char *endPtr;
  int x = 0;
  while (fgets(str, 50, filePtr) != NULL) {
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
  printf("Students loaded successfully\n");
  fclose(filePtr);
}

Student *sortRecords(Student *studentList, bool isAscending,
                     enum sortProperty sortProperty);

void printRecordAtIndex(int i) {
  printf("%s %s %s %c %d %s %f \n", studentList[i].studentID,
         studentList[i].lastName, studentList[i].firstName, studentList[i].sex,
         studentList[i].age, studentList[i].course, studentList[i].GWA);
}

void displayAllRecords() {
  for (int i = 0; i < recordCount; i++) {
    printRecordAtIndex(i);
  }
  printf("Press 1 to sort by GWA\nPress 2 to sort by "
         "lastName\nPress any other key to "
         "continue in menu\n");
  char input = getch();
  switch (input) {
  case '1':
    clear();
    studentList = sortRecords(studentList, ascendingGWA, GWA);
    ascendingGWA = !ascendingGWA;
    displayAllRecords();
    break;
  case '2':
    clear();
    studentList = sortRecords(studentList, ascendingLastName, LASTNAME);
    ascendingLastName = !ascendingLastName;
    displayAllRecords();
    break;
  }
}

Student *sortRecords(Student *studentList, bool isAscending,
                     enum sortProperty sortProperty) {
  // Bubble sort
  Student *studentListCpy = malloc(recordCount * sizeof(Student));
  if (studentListCpy == NULL) {
    perror("Memory not allocated");
  }
  memcpy(studentListCpy, studentList, recordCount * sizeof(Student));
  for (int i = 0; i < recordCount - 1; i++) {
    for (int j = 0; j < recordCount - 1; j++) {
      if (sortProperty == GWA) {
        if (isAscending) {
          if (studentListCpy[j + 1].GWA < studentListCpy[j].GWA) {
            Student temp = studentListCpy[j + 1];
            studentListCpy[j + 1] = studentListCpy[j];
            studentListCpy[j] = temp;
          }
        } else {
          if (studentListCpy[j + 1].GWA > studentListCpy[j].GWA) {
            Student temp = studentListCpy[j + 1];
            studentListCpy[j + 1] = studentListCpy[j];
            studentListCpy[j] = temp;
          }
        }
      }
      if (sortProperty == LASTNAME) {
        if (isAscending) {
          if (strcmp(studentListCpy[j].lastName,
                     studentListCpy[j + 1].lastName) < 0) {
            Student temp = studentListCpy[j + 1];
            studentListCpy[j + 1] = studentListCpy[j];
            studentListCpy[j] = temp;
          }
        } else {
          if (strcmp(studentListCpy[j].lastName,
                     studentListCpy[j + 1].lastName) > 0) {
            Student temp = studentListCpy[j + 1];
            studentListCpy[j + 1] = studentListCpy[j];
            studentListCpy[j] = temp;
          }
        }
      }
    }
  }
  return studentListCpy;
}

int searchRecord(bool isEdit) {
  int recordIndex = -1;
  bool hasFound = false;
  char searchQuery[100];
  printf("Enter student ID: ");
  scanf("%s", searchQuery);
  while (getchar() != '\n')
    ;
  for (int i = 0; i < recordCount; i++) {
    if (strcmp(studentList[i].studentID, searchQuery) == 0) {
      recordIndex = i;
      hasFound = true;
      printRecordAtIndex(i);
    }
  }
  if (!hasFound) {
    printf("No student has been found\n");
  }
  if (!isEdit || !hasFound) {
    printf("Press 1 to search another student, press any other key to continue "
           "to menu");
    char input = getch();
    switch (input) {
    case '1':
      clear();
      if (isEdit) {
        return searchRecord(true);
      } else {
        return searchRecord(false);
      }
      break;
    }
  }
  return recordIndex;
}

void formRecordString(char *toChange, char *label) {
  char change[50];
  printf("Enter new %s: ", label);
  scanf("%s", change);
  while (getchar() != '\n')
    ;
  strcpy(toChange, change);
}

int formStudentID(char *toChange) {
  printf("Enter new Student ID: ");
  char change[50];
  scanf("%s", change);
  while (getchar() != '\n')
    ;
  for (int i = 0; i < recordCount; i++) {
    if (strcmp(change, studentList[i].studentID) == 0) {
      clear();
      printf("Student ID must be unique, press any other key to continue\n");
      getch();
      return 1;
    }
  }
  strcpy(toChange, change);
  return 0;
}

int formSex(char *toChange) {
  printf("Enter new sex (F/M): ");
  char formSex;
  if ((scanf("%c", &formSex) == 1) && (formSex == 'F' || formSex == 'M')) {
    while (getchar() != '\n')
      ;
    *toChange = formSex;
  } else {
    while (getchar() != '\n')
      ;
    clear();
    printf("Wrong input, press any other key to continue");
    char input = getch();
    return 1;
  }
  return 0;
}

int formAge(int *toChange) {
  printf("Enter new age: ");
  int formAge;
  if (scanf("%d", &formAge) == 1 && (formAge > 0)) {
    while (getchar() != '\n')
      ;
    *toChange = formAge;
  } else {
    while (getchar() != '\n')
      ;
    clear();
    printf("Wrong input, press any other key to continue");
    getch();
    return 1;
  }
  return 0;
}

int formGWA(float *toChange) {
  printf("Enter new GWA: ");
  float formGWA;
  if ((scanf("%f", &formGWA) == 1) && (formGWA <= 5.00) && (formGWA >= 1.00)) {
    while (getchar() != '\n')
      ;
    *toChange = formGWA;
  } else {
    while (getchar() != '\n')
      ;
    clear();
    printf("Wrong input, press any other key to continue");
    getch();
    return 1;
  }
  return 0;
}

void editRecord() {
  int recordIndex = searchRecord(true);
  if (recordIndex == -1) {
    printf("Search failed");
    editRecord();
  }
  bool running = true;
  while (running) {
    clear();
    printRecordAtIndex(recordIndex);
    printf("What are you going to edit\n(1) Student ID\n(2) Lastname\n(3) "
           "Firstname\n(4) Sex\n(5) Age\n(6) Course\n(7) GWA\n"
           "(8) Edit another record\n(9) Return to menu");
    char input = getch();
    clear();
    printRecordAtIndex(recordIndex);
    switch (input) {
    case '1':
      formStudentID(studentList[recordIndex].studentID);
      break;
    case '2':
      formRecordString(studentList[recordIndex].lastName, "lastName");
      break;
    case '3':
      formRecordString(studentList[recordIndex].firstName, "firstName");
      break;
    case '4':
      formSex(&studentList[recordIndex].sex);
      break;
    case '5':
      formAge(&studentList[recordIndex].age);
      break;
    case '6':
      formRecordString(studentList[recordIndex].course, "course");
      break;
    case '7':
      formGWA(&studentList[recordIndex].GWA);
      break;
    case '8':
      editRecord();
      break;
    case '9':
      running = false;
      break;
    default:
      printf("Wrong input, press any other key to continue");
      getch();
      break;
    }
  }
}

void addStudent() {
  printf("Create new student");
  bool running = true;
  Student newStudent;
  do {
    clear();
    if (formStudentID(newStudent.studentID))
      continue;
    formRecordString(newStudent.lastName, "Lastname");
    formRecordString(newStudent.firstName, "Firstname");
    if (formSex(&newStudent.sex))
      continue;
    if (formAge(&newStudent.age))
      continue;
    formRecordString(newStudent.course, "Course");
    if (formGWA(&newStudent.GWA)) {
      continue;
    } else {
      running = false;
    }
  } while (running);
  recordCount++;
  studentList = realloc(studentList, recordCount * sizeof(Student));
  if (studentList == NULL) {
    perror("Memory not allocated");
  }
  studentList[recordCount - 1] = newStudent;
  printf("Student added successfully, press any key to continue\n");
  getch();
}

void deleteRecord() {
  int recordIndex = searchRecord(true);
  if (recordIndex == -1) {
    printf("Search failed");
  }

  char *studentID = studentList[recordIndex].studentID;
  int l = recordIndex;
  while (l < recordCount) {
    studentList[l] = studentList[l + 1];
    l++;
  }
  recordCount--;
  studentList = realloc(studentList, recordCount * sizeof(Student));
  if (studentList == NULL) {
    perror("Memory not allocated");
  }
  printf("Student  %s has been deleted, press any key to continue", studentID);
  getch();
}

void summarizeRecords() {}

void saveRecords() {
  filePtr = fopen("students.csv", "w");
  if (filePtr == NULL) {
    printf("'students.csv' not found\n");
  }
  for (int i = 0; i < recordCount; i++) {
    fprintf(filePtr, "%s, %s, %s, %c, %d, %s, %f", studentList[i].studentID,
            studentList[i].lastName, studentList[i].firstName,
            studentList[i].sex, studentList[i].age, studentList[i].course,
            studentList[i].GWA);
  }
  fclose(filePtr);
  printf("Press 1 to try to save again, Press any other key to continue "
         "to menu");
  char input = getch();
  switch (input) {
  case '1':
    saveRecords();
    break;
  }
}

int main() {
  clear();
  loadRecords();
  bool running = true;
  while (running) {
    printf("Welcome to the Student Records Management System\n(1) Display all "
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
      searchRecord(false);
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
      // summarizeRecords();
      break;
    case '7':
      saveRecords();
      break;
    case '8':
      running = false;
      break;
    default:
      printf("Wrong input, press any other key to continue");
      getch();
      break;
    }
    clear();
  }
  free(studentList);
}
