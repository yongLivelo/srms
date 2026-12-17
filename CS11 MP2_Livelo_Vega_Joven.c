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

int saveChanges() {
  filePtr = fopen("students.csv", "w");
  if (filePtr == NULL) {
    printf("'students.csv' not found\n");
    return 1;
  }
  for (int i = 0; i < recordCount; i++) {
    fprintf(filePtr, "%s, %s, %s, %c, %d, %s, %f\n", studentList[i].studentID,
            studentList[i].lastName, studentList[i].firstName,
            studentList[i].sex, studentList[i].age, studentList[i].course,
            studentList[i].GWA);
  }
  fclose(filePtr);
  return 0;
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
  char str[256];
  char *endPtr;
  int x = 0;
  while (fgets(str, sizeof(str), filePtr) != NULL) {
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
    studentList[x].GWA = (float)strtof(token, &endPtr);
    token = NULL;
    x++;
  }
  printf("Students loaded successfully\n");
  fclose(filePtr);
}

void printStudent(Student student) {
  printf("%s %s %s %c %d %s %f \n", student.studentID, student.lastName,
         student.firstName, student.sex, student.age, student.course,
         student.GWA);
}

void printAllStudents(Student *list) {
  for (int i = 0; i < recordCount; i++) {
    printStudent(list[i]);
  }
}

void displayAllRecords() {
  printAllStudents(studentList);
  printf("Press any other key to continue");
  getch();
}

void sortRecords() {
  enum sortProperty { GWA, LASTNAME };
  enum sortProperty sortProperty = GWA;
  enum sortStatus { ASCENDING, DESCENDING };
  enum sortStatus sortStatus = DESCENDING;

  printf("Press 1 to sort by GWA\nPress 2 to sort by lastName\nPress any "
         "other key to continue\nSort Status: %s %s)",
         sortProperty == GWA ? "GWA" : "LASTNAME",
         sortStatus == ASCENDING ? "ASCENDING" : "DESCENDING");
  // Bubble sort
  Student *studentListCpy = malloc(recordCount * sizeof(Student));
  if (studentListCpy == NULL) {
    perror("Memory not allocated");
  }
  memcpy(studentListCpy, studentList, recordCount * sizeof(Student));
  for (int i = 0; i < recordCount - 1; i++) {
    for (int j = 0; j < recordCount - 1; j++) {
      if (sortProperty == GWA) {
        if (sortStatus) {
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
        if (sortStatus) {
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
  printAllStudents(studentListCpy);
  char input = getch();
  switch (input) {
  case '1':
    sortProperty = GWA;
    break;
  case '2':
    sortProperty = LASTNAME;
    break;
  default:
    free(studentListCpy);
    return;
  }
  if (sortStatus == DESCENDING) {
    sortStatus = ASCENDING;
  } else {
    sortStatus = DESCENDING;
  }
  sortRecords();
}

int searchRecord(bool isEdit) {
  int recordIndex = -1;
  bool hasFound = false;
  char searchQuery[50];
  printf("Enter student ID: ");
  scanf("%s", searchQuery);
  while (getchar() != '\n')
    ;
  for (int i = 0; i < recordCount; i++) {
    if (strcmp(studentList[i].studentID, searchQuery) == 0) {
      recordIndex = i;
      hasFound = true;
      printStudent(studentList[i]);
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
  int formStatus = scanf("%c", &formSex);
  while (getchar() != '\n')
    ;
  if ((formStatus == 1) && (formSex == 'F' || formSex == 'M')) {
    *toChange = formSex;
  } else {
    clear();
    printf("Wrong input, press any other key to continue");
    getch();
    return 1;
  }
  return 0;
}

int formAge(int *toChange) {
  printf("Enter new age: ");
  int formAge;
  int formStatus = scanf("%d", &formAge);
  while (getchar() != '\n')
    ;
  if (formStatus == 1 && (formAge > 0)) {
    *toChange = formAge;
  } else {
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
  int formStatus = (scanf("%f", &formGWA));
  while (getchar() != '\n')
    ;
  if ((formStatus == 1) && (formGWA >= 1.00) && (formGWA <= 5.00)) {
    *toChange = formGWA;
  } else {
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
    getch();
    return;
  }
  bool running = true;
  while (running) {
    clear();
    printStudent(studentList[recordIndex]);
    printf("What are you going to edit\n(1) Student ID\n(2) Lastname\n(3) "
           "Firstname\n(4) Sex\n(5) Age\n(6) Course\n(7) GWA\n"
           "(8) Edit another record\n(9) Return to menu");
    char input = getch();
    clear();
    printStudent(studentList[recordIndex]);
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
    if (saveChanges())
      return;
    printf("Student edited successfully, press any key to continue\n");
    getch();
  }
}
void encodeStudent() {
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
    if (formGWA(&newStudent.GWA))
      continue;

    running = false;
  } while (running);
  recordCount++;
  studentList = realloc(studentList, recordCount * sizeof(Student));
  if (studentList == NULL) {
    perror("Memory not allocated");
  }
  studentList[recordCount - 1] = newStudent;
  if (saveChanges())
    return;
  printf("Student added successfully, press any key to continue to menu\n");
  getch();
}

void importStudentsFromFile() {
  filePtr = fopen("additionalstudents.csv", "r");
  if (filePtr == NULL) {
    printf("'additionalstudents.csv' not found \n");
  }
  char str[50];
  char *endPtr;
  int x = recordCount;
  while (fgets(str, 50, filePtr) != NULL) {
    recordCount++;
    studentList = realloc(studentList, recordCount * sizeof(Student));
    if (studentList == NULL) {
      perror("Memory not allocated");
    }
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
  if (saveChanges())
    return;
  printf("Student added successfully, press any key to continue to menu\n");
  getch();
}

void addStudent() {
  printf("Add student, choose a method\n(1) Input by encoding manually (one "
         "student at a time)\n(2) Choose by importing 'additionalstudents.csv' "
         "(multiple students)\nPress any key to continue to menu");
  char input = getch();
  switch (input) {
  case '1':
    encodeStudent();
    break;
  case '2':
    importStudentsFromFile();
    break;
  default:
    return;
  }
}

void deleteRecord() {
  int recordIndex = searchRecord(true);
  if (recordIndex == -1) {
    printf("Search failed");
    getch();
    return;
  }
  char studentID[50];
  strcpy(studentID, studentList[recordIndex].studentID);
  int ptr = recordIndex;
  while (ptr < recordCount - 1) {
    studentList[ptr] = studentList[ptr + 1];
    ptr++;
  }
  recordCount--;
  studentList = realloc(studentList, recordCount * sizeof(Student));
  if (studentList == NULL) {
    perror("Memory not allocated");
  }
  if (saveChanges())
    return;
  printf("Student %s has been deleted, press any key to continue\n", studentID);
  getch();
}

void summarizeRecords() {
  int numStudents, numMaleStudents = 0, numFemaleStudents = 0, cumLaude = 0,
                   magnaCumLaude = 0, summaCumLaude = 0;
  float meanAge, medianAge, modeAge = 0;
  Student valedictorian;

  numStudents = recordCount;
  for (int i = 0; i < recordCount; i++) {
    switch (studentList[i].sex) {
    case 'F':
      numFemaleStudents++;
      break;
    case 'M':
      numMaleStudents++;
      break;
    }
  }

  int ageSum = 0;
  for (int i = 0; i < recordCount; i++) {
    ageSum += studentList[i].age;
  }
  meanAge = (float)ageSum / recordCount;
  Student *studentListCpy = malloc(recordCount * sizeof(Student));
  if (studentListCpy == NULL) {
    perror("Memory not allocated");
  }
  memcpy(studentListCpy, studentList, recordCount * sizeof(Student));
  for (int i = 0; i < recordCount - 1; i++) {
    for (int j = 0; j < recordCount - 1; j++) {
      if (studentListCpy[j + 1].age < studentListCpy[j].age) {
        Student temp = studentListCpy[j + 1];
        studentListCpy[j + 1] = studentListCpy[j];
        studentListCpy[j] = temp;
      }
    }
  }
  if (recordCount % 2 == 0) {
    medianAge = (float)(studentListCpy[recordCount / 2].age +
                        studentListCpy[(recordCount / 2) - 1].age) /
                2;
  } else {
    medianAge = studentListCpy[(recordCount / 2) + 1].age;
  }
  int maxCount = 0;
  for (int i = 0; i < recordCount; i++) {
    int cnt = 0;
    for (int j = 0; j < recordCount; j++) {
      if (studentListCpy[j].age == studentListCpy[i].age)
        cnt++;
    }

    if (cnt > maxCount) {
      maxCount = cnt;
      modeAge = studentListCpy[i].age;
    }
  }

  for (int i = 0; i < recordCount - 1; i++) {
    for (int j = 0; j < recordCount - 1; j++) {
      if (studentListCpy[j + 1].GWA > studentList[j].GWA) {
        Student temp = studentListCpy[j + 1];
        studentListCpy[j + 1] = studentListCpy[j];
        studentListCpy[j] = temp;
      }
    }
  }
  valedictorian = studentListCpy[recordCount - 1];

  for (int i = 0; i < recordCount; i++) {
    if (studentListCpy[i].GWA <= 1.2) {
      summaCumLaude++;
    } else if (studentListCpy[i].GWA <= 1.45 && studentListCpy[i].GWA > 1.2) {
      magnaCumLaude++;
    } else if (studentListCpy[i].GWA <= 1.75 && studentListCpy[i].GWA > 1.45) {
      cumLaude++;
    }
  }
  clear();
  printf(
      "---------------------\nStatistical Overview of Student "
      "Records\n\nTotal Number of Students %d\nNumber of Males: %d\nNumber "
      "of Females: %d\n\nAge Statistics (in Years)\nMean Age: %f\nMedian "
      "Age: %f\nMode Age: %f\n\nTop Academic Honor\nValedictorian: %s %s\nGWA: "
      "%f\n\nLatin Honors Count\nSumma cum laude: %d\nMagna cum laude: "
      "%d\nCum laude: %d\n---------------------\n\nPress any key to continue "
      "to menu",
      numStudents, numMaleStudents, numFemaleStudents, meanAge, medianAge,
      modeAge, valedictorian.firstName, valedictorian.lastName,
      valedictorian.GWA, summaCumLaude, magnaCumLaude, cumLaude);
  getch();
  free(studentListCpy);
}

void saveRecords() {
  printf("Enter the file that you want to save the updated records");
  free(studentList);
}

int main() {
  clear();
  loadRecords();
  bool running = true;
  while (running) {
    printf("Welcome to the Student Records Management System\n(1) Display all "
           "records\n(2) Sort Records\n(3) Search "
           "record\n(4) Edit"
           " record\n(5) Add student\n(6) Delete record\n(7) Summarize "
           "records\n(8) Save and exit\n");
    char input = getch();
    clear();
    switch (input) {
    case '1':
      displayAllRecords();
      break;
    case '2':
      sortRecords();
      break;
    case '3':
      searchRecord(false);
      break;
    case '4':
      editRecord();
      break;
    case '5':
      addStudent();
      break;
    case '6':
      deleteRecord();
      break;
    case '7':
      summarizeRecords();
      break;
    case '8':
      saveRecords();
      running = false;
      break;
    default:
      printf("Wrong input, press any other key to continue");
      getch();
      break;
    }
    clear();
  }
}
