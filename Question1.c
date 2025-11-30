#include <stdio.h>
#include <string.h>

struct std{
    char name[20];
    int roll,m1,m2,m3;
    float percent;
    char grade[3];
};

int isValidName(char name[]){
    int i;
    for(i=0;name[i]!='\0';i++){
        if(!((name[i]>='A' && name[i]<='Z') || (name[i]>='a' && name[i]<='z'))){
            return 0;
        }
    }
    return 1;
}

int isValidGrade(char g[]){
    if(strcmp(g,"A+")==0) return 1;
    if(strcmp(g,"A")==0) return 1;
    if(strcmp(g,"B+")==0) return 1;
    if(strcmp(g,"B")==0) return 1;
    if(strcmp(g,"C")==0) return 1;
    if(strcmp(g,"F")==0) return 1;
    return 0;
}

void assignGrade(struct std *s){
    if(s->percent>=90) strcpy(s->grade,"A+");
    else if(s->percent>=80) strcpy(s->grade,"A");
    else if(s->percent>=70) strcpy(s->grade,"B+");
    else if(s->percent>=60) strcpy(s->grade,"B");
    else if(s->percent>=50) strcpy(s->grade,"C");
    else strcpy(s->grade,"F");
}

int main(){
    struct std student[50],temp;
    int n=0,entered=0;
    int choice,i,j;

    while(1){
        printf("\n--- MENU ---\n");
        printf("1. Enter student records\n");
        printf("2. Display all students\n");
        printf("3. Search by roll number\n");
        printf("4. Search by name\n");
        printf("5. Find students by grade\n");
        printf("6. Class average and above/below average\n");
        printf("7. Display rank list\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);

        if(choice==1){
            printf("Enter number of students: ");
            scanf("%d",&n);

            for(i=0;i<n;i++){
                printf("\nEnter name for student %d: ",i+1);
                scanf("%s",student[i].name);
                while(!isValidName(student[i].name)){
                    printf("Invalid name! Only letters allowed. Enter again: ");
                    scanf("%s",student[i].name);
                }

                printf("Enter roll number: ");
                scanf("%d",&student[i].roll);

                while(student[i].roll<=0){
                    printf("Roll must be positive! Enter again: ");
                    scanf("%d",&student[i].roll);
                }

                for(j=0;j<i;j++){
                    while(student[i].roll==student[j].roll){
                        printf("Roll already exists! Enter unique roll: ");
                        scanf("%d",&student[i].roll);
                    }
                }

                printf("Enter marks for subject 1: ");
                scanf("%d",&student[i].m1);
                while(student[i].m1<0 || student[i].m1>100){
                    printf("Marks must be in 0-100. Enter again: ");
                    scanf("%d",&student[i].m1);
                }

                printf("Enter marks for subject 2: ");
                scanf("%d",&student[i].m2);
                while(student[i].m2<0 || student[i].m2>100){
                    printf("Marks must be in 0-100. Enter again: ");
                    scanf("%d",&student[i].m2);
                }

                printf("Enter marks for subject 3: ");
                scanf("%d",&student[i].m3);
                while(student[i].m3<0 || student[i].m3>100){
                    printf("Marks must be in 0-100. Enter again: ");
                    scanf("%d",&student[i].m3);
                }

                student[i].percent=(student[i].m1+student[i].m2+student[i].m3)/3.0;
                assignGrade(&student[i]);
            }

            entered=1;
        }

        else if(choice==2){
            if(!entered){
                printf("Enter student records first.\n");
                continue;
            }

            printf("\nName\tRoll\tPercent\tGrade\n");
            for(i=0;i<n;i++){
                printf("%s\t%d\t%.2f\t%s\n",student[i].name,student[i].roll,student[i].percent,student[i].grade);
            }
        }

        else if(choice==3){
            if(!entered){
                printf("Enter student records first.\n");
                continue;
            }

            int r,found=0;
            printf("Enter roll to search: ");
            scanf("%d",&r);

            for(i=0;i<n;i++){
                if(student[i].roll==r){
                    printf("Found: %s %d %.2f %s\n",student[i].name,student[i].roll,student[i].percent,student[i].grade);
                    found=1;
                }
            }
            if(!found) printf("No student found.\n");
        }

        else if(choice==4){
            if(!entered){
                printf("Enter student records first.\n");
                continue;
            }

            char nm[20];
            int found=0;
            printf("Enter name: ");
            scanf("%s",nm);

            for(i=0;i<n;i++){
                if(strcmp(student[i].name,nm)==0){
                    printf("Found: %s %d %.2f %s\n",student[i].name,student[i].roll,student[i].percent,student[i].grade);
                    found=1;
                }
            }
            if(!found) printf("No match found.\n");
        }

        else if(choice==5){
            if(!entered){
                printf("Enter student records first.\n");
                continue;
            }

            char g[3];
            printf("Enter grade to search (A+,A,B+,B,C,F): ");
            scanf("%s",g);

            while(!isValidGrade(g)){
                printf("Invalid grade! Enter again (A+,A,B+,B,C,F): ");
                scanf("%s",g);
            }

            int found=0;
            for(i=0;i<n;i++){
                if(strcmp(student[i].grade,g)==0){
                    printf("%s %d %.2f %s\n",student[i].name,student[i].roll,student[i].percent,student[i].grade);
                    found=1;
                }
            }

            if(!found) printf("No students with that grade.\n");
        }

        else if(choice==6){
            if(!entered){
                printf("Enter student records first.\n");
                continue;
            }

            float avg=0;
            for(i=0;i<n;i++){
                avg+=student[i].percent;
            }
            avg/=n;

            printf("Class average = %.2f\n",avg);

            printf("\nAbove average:\n");
            for(i=0;i<n;i++){
                if(student[i].percent>avg){
                    printf("%s %.2f\n",student[i].name,student[i].percent);
                }
            }

            printf("\nBelow average:\n");
            for(i=0;i<n;i++){
                if(student[i].percent<avg){
                    printf("%s %.2f\n",student[i].name,student[i].percent);
                }
            }
        }

        else if(choice==7){
            if(!entered){
                printf("Enter student records first.\n");
                continue;
            }

            for(i=0;i<n;i++){
                for(j=i+1;j<n;j++){
                    if(student[j].percent>student[i].percent){
                        temp=student[i];
                        student[i]=student[j];
                        student[j]=temp;
                    }
                }
            }

            printf("\nRank\tName\tPercent\n");
            for(i=0;i<n;i++){
                printf("%d\t%s\t%.2f\n",i+1,student[i].name,student[i].percent);
            }
        }

        else if(choice==8){
            printf("Exiting...");
            break;
        }

        else{
            printf("Invalid choice!\n");
        }
    }

    return 0;
}
