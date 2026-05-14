#include <stdio.h>
#include <string.h>
#include <stdlib.h>
// Structure for student details
struct node {
    long int Register_no;
    char Student_Name[20];
    char Father_Name[20];
    long long int Phone_No;
    int Cut_Off;
    int Maths;
    int Physics;
    int Chemistry;
    char cs1[10];
    char cs2[10];
    char cs3[10];
    char allocated_course[10];
    struct node *left;
    struct node *right;
}*head=NULL, *temp=NULL;

// Structure for course details
struct Course {
    char code[10];
    int min_cutoff;
};
struct Course courses[] = {  //Available Courses And its minimum CuttOff Requirements
    {"BE01", 145},   // BE - Civil Engineering
    {"BE02", 160},   // BE - Electrical and Electronics Engineering
    {"BE03", 175},   // BE - Electronics and Communication Engineering
    {"BE04", 185},   // BE - Computer Science and Engineering
    {"BE05", 140},   // BE - Mechanical Engineering
    {"BE06", 165},   // BE - Bio Medical Engineering Engineering
    {"BT01", 180},   // BTech - Information Technology
    {"BT02", 185},   // BTech - Artificial Intelligence And Data Science
    {"BT03", 170}    // BTech - Bio-Technology
};
// Function declarations
struct node *createnode(long int, char[], char[], long long int, int, int, int, int, char[], char[], char[]);
struct node *insert(struct node*, long int, char[], char[], long long int, int, int, int, int, char[], char[], char[]);
void Display_Rank(struct node*);
void Display(struct node*);
void allocateCourses(struct node*);
void displayStudentsWithCourses(struct node*);
void saveToFile(struct node*, char[]);
void readFromFile();
float averageCutOff(struct node*);
void computeAverageCutOff(struct node*, int*, int*);
void generateAdmissionReport();
struct node* searchByRegisterNo(struct node*, long int);
void displayStudentByRegisterNo(struct node*, long int);
struct node* deleteNode(struct node*, long int);
struct node* minValueNode(struct node*);
void deleteStudentByRegisterNo(struct node*, long int);
int main() {
    int ch;
    long int searchRegisterNo;
    char filename[50];
    int Maths, Physics, Chemistry;
    long int Register_no;
    char Student_Name[20], Father_Name[20];
    long long int Phone_No;
    float Cut_Off;
    char cs1[10], cs2[10], cs3[10];
    printf("\n-----------------------------------------------------------------");
    printf("\n\t\t Engineering Admission Portal \n");
    printf("\n-----------------------------------------------------------------");
    printf("\n\t\tAdmissions Open 2024-2025");
    printf("\nCourse Code\t\t Course \t\t\t Min Cut-Off \n");
    printf("\n BE01  -  BE  - Civil Engineering\t\t\t\t-145");
    printf("\n BE02  -  BE  - Electrical and Electronics Engineering\t\t-160");
    printf("\n BE03  -  BE  - Electronics and Communication Engineering\t-175");
    printf("\n BE04  -  BE  - Computer Science and Engineering\t\t-185");
    printf("\n BE05  -  BE  - Mechanical Engineering\t\t\t\t-140");
    printf("\n BE06  -  BE  - Bio Medical Engineering Engineering\t   	-165");
    printf("\n BT01  -  BTech - Information Technology\t\t\t-180");
    printf("\n BT02  -  BTech - Artificial Intelligence And Data Science\t-185");
    printf("\n BT03  -  BTech - Bio-Technology \t\t                -170");
    while (1) {
        printf("\n\nEnter Your Choice\n");
        printf("\n1- Fill Basic Details\n");
        printf("\n2- Display Rank List\n");
        printf("\n3- Display Applied Students\n");
        printf("\n4- Display Students with Allocated Courses\n");
        printf("\n5- Save Details to File\n");
        printf("\n6- Read Details from File\n");
        printf("\n7- Display Average Cut-Off\n");
        printf("\n8- Generate Admission Report\n");
        printf("\n9- Search student by register number\n");
        printf("\n10-Delete the student by register number\n");
        printf("\n11- Exit\n");
        scanf("%d", &ch);
        switch (ch) {
            case 1:
                printf("\nEnter your Register Number:");
                scanf("%ld", &Register_no);
                printf("\nEnter Student Name:");
                scanf("%s", Student_Name);
                printf("\nEnter your Father's Name:");
                scanf("%s", Father_Name);
                printf("\nEnter your Phone Number:");
                scanf("%lld", &Phone_No);
                printf("\nEnter your Maths Mark:");
                scanf("%d", &Maths);
                printf("\nEnter your Physics Mark:");
                scanf("%d", &Physics);
                printf("\nEnter your Chemistry Mark:");
                scanf("%d", &Chemistry);
                Cut_Off = Maths + ((Chemistry + Physics) / 2);
                printf("Enter Your First Course Preference :");
                scanf("%s", cs1);
                printf("Enter Your Second Course Preference :");
                scanf("%s", cs2);
                printf("Enter Your Third Course Preference :");
                scanf("%s", cs3);
                head = insert(head, Register_no, Student_Name, Father_Name, Phone_No, Maths, Physics, Chemistry, Cut_Off, cs1, cs2, cs3);
                printf("\nDetails Uploaded Successfully!\n");
                break;
            case 2:
                printf("\n Cutoff Based Rank List\n");
                printf("\nrank\nRegister NO\tStudent Name\tFather Name\tPhone No\tMaths\tPhysics\tChemistry\tCut-Off\tChoice 1\tChoice 2\tChoice 3\n");
                Display_Rank(head);
                break;
            case 3:
                printf("Applied Students\n");
                printf("\nRegister NO\tStudent Name\tFather Name\tPhone No\tMaths\tPhysics\tChemistry\tCut-Off\tChoice 1\tChoice 2\tChoice 3\n");
                Display(head);
                break;
            case 4:
                printf("Students with Allocated Courses\n");
                printf("\nRegister NO\tStudent Name\tCut-Off\tAllocated Course\n");
                allocateCourses(head);
                displayStudentsWithCourses(head);
                break;
            case 5:
                printf("Enter the filename to save the details: ");
                scanf("%s", filename);
                saveToFile(head, filename);
                break;
            case 6:
                readFromFile();
                Display(head);
                break;
            case 7:
            	printf("Average Cut-Off: %.2f\n", averageCutOff(head));
                break;
            case 8:
                generateAdmissionReport();
                break;
            case 9:
            	printf("Enter Register Number to search: ");
                scanf("%ld", &searchRegisterNo);
                displayStudentByRegisterNo(head, searchRegisterNo);
                break;
            case 10:
            	printf("Enter the Register Number to delete: ");
                scanf("%ld", &searchRegisterNo);
                deleteStudentByRegisterNo(head, searchRegisterNo);
            break;
            case 11:
                return 0;
            default:
                printf("<<<<<< INVALID CHOICE >>>>>>\n");
        }
    }
}
// Algorithm to create a node for BST
struct node *createnode(long int a, char b[], char c[], long long int d, int e, int f, int g, int h, char cs1[], char cs2[], char cs3[]) {
    temp = (struct node*)malloc(sizeof(struct node));
    temp->Register_no = a;
    strcpy(temp->Student_Name, b);
    strcpy(temp->Father_Name, c);
    temp->Phone_No = d;
    temp->Maths = e;
    temp->Physics = f;
    temp->Chemistry = g;
    temp->Cut_Off = h;
    strcpy(temp->cs1, cs1);
    strcpy(temp->cs2, cs2);
    strcpy(temp->cs3, cs3);
    strcpy(temp->allocated_course, "NIL"); 
    temp->left = NULL;
    temp->right = NULL;
    return temp;
}
// Algorithm to insert a node for BST
struct node *insert(struct node* T, long int a, char b[], char c[], long long int d, int e, int f, int g, int h, char cs1[], char cs2[], char cs3[]) {
    if(T == NULL)
        T = createnode(a, b, c, d, e, f, g, h, cs1, cs2, cs3);
    else if(h > T->Cut_Off)
        T->right = insert(T->right, a, b, c, d, e, f, g, h, cs1, cs2, cs3);
    else if(h < T->Cut_Off)
        T->left = insert(T->left, a, b, c, d, e, f, g, h, cs1, cs2, cs3);
    return T;
}
// Function to recursively save student details to a file
void saveStudentDetailsToFile(struct node* T, FILE *fp) {
    if (T != NULL) {
        fprintf(fp, "%ld\t%s\t%s\t%lld\t%d\t%d\t%d\t%d\t%s\t%s\t%s\t%s\n", T->Register_no, T->Student_Name, T->Father_Name, T->Phone_No, T->Maths, T->Physics, T->Chemistry, T->Cut_Off, T->cs1, T->cs2, T->cs3, T->allocated_course);
        saveStudentDetailsToFile(T->left, fp);
        saveStudentDetailsToFile(T->right, fp);
    }
}
// Function to save student details to a file
void saveToFile(struct node* T, char filename[]) {
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    saveStudentDetailsToFile(T, fp);
    fclose(fp);
    printf("Details saved to %s successfully.\n", filename);
}
// Function to read student details from a file
void readFromFile() {
    char filename[50];
    printf("Enter the filename to read the details: ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file for reading.\n");
        return;
    }
    head = NULL;
    long int Register_no;
    char Student_Name[20], Father_Name[20], cs1[10], cs2[10], cs3[10], allocated_course[10];
    long long int Phone_No;
    int Maths, Physics, Chemistry, Cut_Off;
    while (fscanf(fp, "%ld\t%s\t%s\t%lld\t%d\t%d\t%d\t%d\t%s\t%s\t%s\t%s\n", &Register_no, Student_Name, Father_Name, &Phone_No, &Maths, &Physics, &Chemistry, &Cut_Off, cs1, cs2, cs3, allocated_course) == 12) {
        head = insert(head, Register_no, Student_Name, Father_Name, Phone_No, Maths, Physics, Chemistry, Cut_Off, cs1, cs2, cs3);
    }
    fclose(fp);
    printf("Details read from %s successfully.\n", filename);
}
// Function to allocate courses to students based on their preferences and cutoff
void allocateCourses(struct node* T) {
    if (T != NULL) {
        allocateCourses(T->left);
        int preference_found = 0;
        int i;
        for (i = 0; i < sizeof(courses) / sizeof(courses[0]); i++) {
            if (strcmp(T->cs1, courses[i].code) == 0 && T->Cut_Off >= courses[i].min_cutoff) {
                strcpy(T->allocated_course, courses[i].code);
                preference_found = 1; 
                break;
            }
        }
        if (!preference_found) {
            for (i = 0; i < sizeof(courses) / sizeof(courses[0]); i++) {
                if (strcmp(T->cs2, courses[i].code) == 0 && T->Cut_Off >= courses[i].min_cutoff) {
                    strcpy(T->allocated_course, courses[i].code);
                    preference_found = 1; 
                    break;
                }
            }
        }
        if (!preference_found) {
            for (i = 0; i < sizeof(courses) / sizeof(courses[0]); i++) {
                if (strcmp(T->cs3, courses[i].code) == 0 && T->Cut_Off >= courses[i].min_cutoff) {
                    strcpy(T->allocated_course, courses[i].code);
                    preference_found = 1;
                    break;
                }
            }
        }
        if (!preference_found) {
            strcpy(T->allocated_course, "NIL");
        }
        allocateCourses(T->right);
    }
}
// Function to display student details along with allocated course
void displayStudentsWithCourses(struct node* T) {
    if (T != NULL) {
        displayStudentsWithCourses(T->left);
        printf("\n%ld\t%s\t%d\t%s", T->Register_no, T->Student_Name, T->Cut_Off, T->allocated_course);
        displayStudentsWithCourses(T->right);
    }
}
// Algorithm for inorder traversal
void Display(struct node* T) {
    if (T != NULL) {
        printf("\n%ld\t%s\t%s\t%lld\t%d\t%d\t%d\t%d\t%s\t%s\t%s", T->Register_no, T->Student_Name, T->Father_Name, T->Phone_No, T->Maths, T->Physics, T->Chemistry, T->Cut_Off, T->cs1, T->cs2, T->cs3);
        Display(T->left);
        Display(T->right);    
    }
}
// Algorithm for descending order traversal
void Display_Rank(struct node *T) {
    static int rank = 0;
    if (T != NULL) {
        Display_Rank(T->right);
        rank++;
        printf("\n%d\t%ld\t%s\t%s\t%lld\t%d\t%d\t%d\t%d\t%s\t%s\t%s",rank, T->Register_no, T->Student_Name, T->Father_Name, T->Phone_No, T->Maths, T->Physics, T->Chemistry, T->Cut_Off, T->cs1, T->cs2, T->cs3);
        Display_Rank(T->left);
    }
}

// Function to calculate the average cutoff of all students
float averageCutOff(struct node* T) {
    int sum = 0, count = 0;
    computeAverageCutOff(T, &sum, &count);
    if (count != 0) {
        return (float)sum / count;
    } else {
        return 0.0;
    }
}
//Function to compute the sum and count of cutoffs
void computeAverageCutOff(struct node* T, int* sum, int* count) {
    if (T != NULL) {
        computeAverageCutOff(T->left, sum, count);
        *sum += T->Cut_Off;
        (*count)++;
        computeAverageCutOff(T->right, sum, count);
    }
}
// Function to generate an admission report
void generateAdmissionReport() {
    FILE *fp = fopen("Admission_Report.txt", "a"); // Open the file in append mode
    if (fp == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    fprintf(fp, "\nAdmission Report\n");
    fprintf(fp, "\nRegister NO\tStudent Name\tCut-Off\tAllocated Course\n");

    appendStudentDetailsToFile(head, fp); // Append student details to the file
    fclose(fp);
    printf("Admission report generated successfully.\n");
}
// Function to recursively append student details to the file
void appendStudentDetailsToFile(struct node* T, FILE *fp) {
    if (T != NULL) {
        fprintf(fp, "%ld\t%s\t%d\t%s\n", T->Register_no, T->Student_Name, T->Cut_Off, T->allocated_course);
        appendStudentDetailsToFile(T->left, fp);
        appendStudentDetailsToFile(T->right, fp);
    }
}
struct node* searchByRegisterNo(struct node* root, long int registerNo) {
    if (root == NULL || root->Register_no == registerNo) {
        return root;
    }
    // If the register number is greater than the current node's register number, search in the right subtree
    if (root->Register_no < registerNo) {
        return searchByRegisterNo(root->right, registerNo);
    }
    // If the register number is smaller than the current node's register number, search in the left subtree
    return searchByRegisterNo(root->left, registerNo);
}
// Function to display student details by register number
void displayStudentByRegisterNo(struct node* root, long int registerNo) {
    struct node* result = searchByRegisterNo(root, registerNo);
    if (result == NULL) {
        printf("Student with Register Number %ld not found.\n", registerNo);
    } else {
        printf("\n%ld\t%s\t%s\t%lld\t%d\t%d\t%d\t%d\t%s\t%s\t%s\n", result->Register_no, result->Student_Name, result->Father_Name, result->Phone_No, result->Maths, result->Physics, result->Chemistry, result->Cut_Off, result->cs1, result->cs2, result->cs3);
    }
}
// Function to find the node with minimum value in a given BST
struct node* minValueNode(struct node* T) {
    struct node* current = T;
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}
// Function to delete the node with given register number from BST
struct node* deleteNode(struct node* root, long int registerNo) {
    if (root == NULL) {
        return root;
    }
    if (registerNo < root->Register_no) {
        root->left = deleteNode(root->left, registerNo);
    } else if (registerNo > root->Register_no) {
        root->right = deleteNode(root->right, registerNo);
    } else {
        if (root->left == NULL) {
            struct node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct node* temp = root->left;
            free(root);
            return temp;
        }
        struct node* temp = minValueNode(root->right);
        root->Register_no = temp->Register_no;
        root->right = deleteNode(root->right, temp->Register_no);
    }
    return root;
}
// Function to delete student by register number
void deleteStudentByRegisterNo(struct node* T, long int registerNo) {
    head = deleteNode(T, registerNo);
    printf("Student with Register Number %ld deleted successfully.\n", registerNo);
}
