#include <stdio.h>
#include <string.h>

struct Date{
    int day;
    int month;
    int year;
};

struct Employee{
    int empID;
    char name[50];
    char dept[20];
    char designation[20];
    float salary;
    struct Date joinDate;
    char phone[15];
    char email[50];
};

int calcExperience(struct Date join, struct Date today){
    int years = today.year - join.year;
    if(today.month < join.month || (today.month == join.month && today.day < join.day)){
        years = years - 1;
    }
    return years;
}

int main(){
    struct Employee emp[50];
    int n = 0;
    int choice;
    int i;

    struct Date today = {30,11,2025}; 

    while(1){
        printf("\n--- Employee Management Menu ---\n");
        printf("1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Search by Department\n");
        printf("4. Search by Designation\n");
        printf("5. Search by Minimum Experience\n");
        printf("6. Department-wise Salary Stats\n");
        printf("7. Annual Appraisal\n");
        printf("8. Promotion Eligibility (>3 years)\n");
        printf("9. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);

        if(choice == 1){
            struct Employee e;
            e.empID = n + 1001;

            printf("Enter employee name: ");
            scanf(" %[^\n]", e.name);

            int deptChoice = 0;
            while(deptChoice < 1 || deptChoice > 5){
                printf("Select department:\n1.IT\n2.HR\n3.Finance\n4.Marketing\n5.Operations\nChoice: ");
                scanf("%d",&deptChoice);
            }
            if(deptChoice == 1) strcpy(e.dept,"IT");
            if(deptChoice == 2) strcpy(e.dept,"HR");
            if(deptChoice == 3) strcpy(e.dept,"Finance");
            if(deptChoice == 4) strcpy(e.dept,"Marketing");
            if(deptChoice == 5) strcpy(e.dept,"Operations");

            int desChoice = 0;
            while(desChoice < 1 || desChoice > 5){
                printf("Select designation:\n1.Intern\n2.Junior\n3.Senior\n4.Manager\n5.Director\nChoice: ");
                scanf("%d",&desChoice);
            }
            if(desChoice == 1) strcpy(e.designation,"Intern");
            if(desChoice == 2) strcpy(e.designation,"Junior");
            if(desChoice == 3) strcpy(e.designation,"Senior");
            if(desChoice == 4) strcpy(e.designation,"Manager");
            if(desChoice == 5) strcpy(e.designation,"Director");

            printf("Enter salary: ");
            scanf("%f",&e.salary);

            printf("Enter joining date (dd mm yyyy): ");
            scanf("%d %d %d",&e.joinDate.day,&e.joinDate.month,&e.joinDate.year);

            printf("Enter phone number: ");
            scanf("%s", e.phone);

            printf("Enter email: ");
            scanf("%s", e.email);

            emp[n] = e;
            n = n + 1;
            printf("Employee added successfully! ID: %d\n", e.empID);
        }

        else if(choice == 2){
            printf("\nAll Employees:\n");
            for(i=0;i<n;i++){
                int exp = calcExperience(emp[i].joinDate, today);
                printf("ID:%d Name:%s Dept:%s Desig:%s Salary:%.2f Exp:%d yrs Phone:%s Email:%s\n",
                    emp[i].empID, emp[i].name, emp[i].dept, emp[i].designation, emp[i].salary, exp, emp[i].phone, emp[i].email);
            }
        }

        else if(choice == 3){
            printf("Select department:\n1.IT\n2.HR\n3.Finance\n4.Marketing\n5.Operations\nChoice: ");
            int d;
            scanf("%d",&d);
            char dept[20];
            if(d==1) strcpy(dept,"IT");
            if(d==2) strcpy(dept,"HR");
            if(d==3) strcpy(dept,"Finance");
            if(d==4) strcpy(dept,"Marketing");
            if(d==5) strcpy(dept,"Operations");
            printf("Employees in %s:\n",dept);
            for(i=0;i<n;i++){
                if(strcmp(emp[i].dept,dept)==0){
                    printf("ID:%d Name:%s Desig:%s Salary:%.2f\n",
                        emp[i].empID, emp[i].name, emp[i].designation, emp[i].salary);
                }
            }
        }

        else if(choice == 4){
            printf("Select designation:\n1.Intern\n2.Junior\n3.Senior\n4.Manager\n5.Director\nChoice: ");
            int d;
            scanf("%d",&d);
            char des[20];
            if(d==1) strcpy(des,"Intern");
            if(d==2) strcpy(des,"Junior");
            if(d==3) strcpy(des,"Senior");
            if(d==4) strcpy(des,"Manager");
            if(d==5) strcpy(des,"Director");
            printf("Employees with designation %s:\n",des);
            for(i=0;i<n;i++){
                if(strcmp(emp[i].designation,des)==0){
                    printf("ID:%d Name:%s Dept:%s Salary:%.2f\n",
                        emp[i].empID, emp[i].name, emp[i].dept, emp[i].salary);
                }
            }
        }

        else if(choice == 5){
            int yrs;
            printf("Enter minimum years of experience: ");
            scanf("%d",&yrs);
            printf("Employees with >= %d years:\n",yrs);
            for(i=0;i<n;i++){
                int exp = calcExperience(emp[i].joinDate,today);
                if(exp >= yrs){
                    printf("ID:%d Name:%s Dept:%s Desig:%s Exp:%d yrs\n",
                        emp[i].empID, emp[i].name, emp[i].dept, emp[i].designation, exp);
                }
            }
        }

        else if(choice == 6){
            printf("Select department:\n1.IT\n2.HR\n3.Finance\n4.Marketing\n5.Operations\nChoice: ");
            int d;
            scanf("%d",&d);
            char dept[20];
            if(d==1) strcpy(dept,"IT");
            if(d==2) strcpy(dept,"HR");
            if(d==3) strcpy(dept,"Finance");
            if(d==4) strcpy(dept,"Marketing");
            if(d==5) strcpy(dept,"Operations");

            float total=0, min=0, max=0;
            int count=0;
            for(i=0;i<n;i++){
                if(strcmp(emp[i].dept,dept)==0){
                    if(count==0){
                        min = emp[i].salary;
                        max = emp[i].salary;
                    } else {
                        if(emp[i].salary < min) min = emp[i].salary;
                        if(emp[i].salary > max) max = emp[i].salary;
                    }
                    total = total + emp[i].salary;
                    count = count + 1;
                }
            }
            if(count>0){
                printf("Department %s - Avg:%.2f Min:%.2f Max:%.2f\n",dept,total/count,min,max);
            } else printf("No employees in this department.\n");
        }

        else if(choice == 7){
            float perc;
            for(i=0;i<n;i++){
                printf("Enter appraisal percent (5-15) for %s: ", emp[i].name);
                scanf("%f",&perc);
                if(perc<5) perc=5;
                if(perc>15) perc=15;
                emp[i].salary = emp[i].salary + (emp[i].salary * perc / 100);
            }
            printf("Annual appraisal applied.\n");
        }

        else if(choice == 8){
            printf("Employees eligible for promotion (>3 years experience):\n");
            for(i=0;i<n;i++){
                int exp = calcExperience(emp[i].joinDate,today);
                if(exp > 3){
                    printf("ID:%d Name:%s Dept:%s Desig:%s Exp:%d yrs\n",
                        emp[i].empID, emp[i].name, emp[i].dept, emp[i].designation, exp);
                }
            }
        }

        else if(choice == 9){
            printf("Exiting...\n");
            break;
        }

        else{
            printf("Invalid choice.\n");
        }
    }

    return 0;
}

