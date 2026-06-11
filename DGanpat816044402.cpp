// DILLON GANPAT
// 816044402
// COMP 1603
// ASSIGNMENT 1



#include <iostream>
#include <fstream>
#include <cstdlib>


using namespace std;


char *getGrade(int* mark) {
	
	
 // markscheme-	A (80-100), B (70-79), C (60-69), D (50-59), F (< 50)
	
    if (*mark >= 80) return "A";
    
    if (*mark >= 70) return "B";
    
    if (*mark >= 60) return "C";
    
    if (*mark >= 50) return "D";
    
    if (*mark < 50) return "F"; 
}




struct stu_rec {
    int ID;       //student id
    int n;        //number of courses/subjects
    int arr[4];   // scores 
    int admit;   //The admit types are: n1, cape and non standard 
};





void ProcessData(stu_rec *STU_ARR[]) {
	
	//used malloc for memory allocation 
    int *totalStudentsNumber = &STU_ARR[0]->n;
    
    int *nonStandardAdmissionCount = (int*)malloc(sizeof(int));
    
    int *maximumSubjectsID = (int*)malloc(sizeof(int));
    
    int *maximumSubjects = (int*)malloc(sizeof(int));
    
    double *highestAvg = (double*)malloc(sizeof(double));
    
    int *highestAverageID = (int*)malloc(sizeof(int));
    
    double* sum = (double*)malloc(sizeof(double)); 
    
    
    
			    //initialization 
			    *nonStandardAdmissionCount = 0;
			    *maximumSubjects = 0;
			    *highestAvg = 0;
			    *maximumSubjectsID = 0;
			    *highestAverageID = 0;
			  
  
  
    cout << "============================================================================================================";
    cout << endl; 
    


    int *i = (int*)malloc(sizeof(int));
    
    for (*i = 1; *i <= *totalStudentsNumber; (*i)++) {
        stu_rec *student = *(STU_ARR + *i);
        
        *sum = 0.0;


      cout << "ID= " << student->ID;
	  cout << " ADMIT= " << student->admit;
      cout << " No Subj= " << student->n;
      cout << " Scores= ";



        int *x = (int*)malloc(sizeof(int));
        
        for (*x = 0; *x < student->n; (*x)++) {
        	cout << student->arr[*x] << "(" << getGrade(&student->arr[*x]) << ") ";
        	*sum = *sum + student->arr[*x];
        }
        
        free(x);




        //average calculation 
        double *average = (double*)malloc(sizeof(double));      
		     
        *average = *sum / student->n;  
        cout << " Average= " << *average;
        
        if (*average < 50) 
            cout << " WARNING";
        cout << endl;
        free(average);



        //count for admission type 3
        if (student->admit == 3) (*nonStandardAdmissionCount)++;


        //max subjects   
        if (student->n > *maximumSubjects) {
            *maximumSubjects = student->n;
            *maximumSubjectsID = student->ID;
        }
        
        
        
        
        //highest average    
        if (*average > *highestAvg) {
            *highestAvg = *average;
            *highestAverageID = student->ID;
        }
        
        
    }
    
    
    free(i);
    
    
    
    
    
    //Exact output format from sample
    cout << "===============================================" << endl; 
    cout << "STUDENTS THAT CAME THROUGH THE N1 PROGRAMME" << endl;
    cout << "===============================================" << endl; 
    
	cout << "ID" << "         " << "NUMBER OF COURSES" << endl; 
		
    int *y = (int*)malloc(sizeof(int));
    
    for (*y = 1; *y <= *totalStudentsNumber; (*y)++) {
        if (STU_ARR[*y]->admit == 1) {
        	
            cout << STU_ARR[*y]->ID << "            " << STU_ARR[*y]->n << endl;
        }
        
    }
    
    
   		 free(y);
    
    


    //exact output formatting as sample
    cout << "=============================================================="<< endl; 
    cout << "STUDENTS THAT CAME THROUGH THE CAPE PROGRAMME AND >=3 COURSES" << endl;
    cout << "=============================================================" << endl; 
    
    cout << "ID" << "         " << "NUMBER OF COURSES" << endl;  // pasted this line from above 



    int *z = (int*)malloc(sizeof(int));
    
    
    for (*z = 1; *z <= *totalStudentsNumber; (*z)++) {
    	
        if (STU_ARR[*z]->admit == 2 && STU_ARR[*z]->n >= 3) {
            cout << STU_ARR[*z]->ID << "              " << STU_ARR[*z]->n << endl;
        }
    }
    
   	 free(z);
    
    
    
    
    
    cout << "================================================" << endl; 
    
    
    cout << "No. of students coming through a non-standard programme= " << *nonStandardAdmissionCount << endl; 
    cout << "No. of candidates= " << *totalStudentsNumber << endl; 
    cout << "Max Number of Subjects Taken= " << *maximumSubjects << " by ID=" << *maximumSubjectsID << endl; 
    cout << "Highest Average= " << *highestAvg << "   Candidate= " << *highestAverageID << endl; 


			
				//memory deallocation    
				free(highestAvg);
				free(highestAverageID);
				free(maximumSubjects);
				free(maximumSubjectsID);
				free(nonStandardAdmissionCount);
				free(sum);
			}



int main() {
	
	//open file
    ifstream inputFile("students25.txt");
    
    //Unsuccessfully opened
    if (!inputFile.is_open()) {
        cout << "Error opening file. Aborting... ";
        return 1;
    }
    
    //successfully opened
    cout << "File students25.txt opened." << endl;     //identical message from output
    
    stu_rec **STU_ARR = (stu_rec**)malloc(101 * sizeof(stu_rec*));     
    
    int count = 0;
    int ID, n, admit;
   
   
    inputFile >> ID; 
    while (ID != -1) {       
    
        inputFile >> n;

        stu_rec *student = (stu_rec*)malloc(sizeof(stu_rec));
        
        student->ID = ID;
        student->n = n;
  
        int *i = (int*)malloc(sizeof(int));
        
        
        for (*i = 0; *i < n; (*i)++)
        
            inputFile >> student->arr[*i];
        free(i);

        inputFile >> student->admit;
        *(STU_ARR + (++count)) = student;
        
        inputFile >> ID; 
    }


    STU_ARR[0] = (stu_rec*)malloc(sizeof(stu_rec));
    
    
    STU_ARR[0]->n = count; 



    inputFile.close();



    //calling the Process Data function 
    ProcessData(STU_ARR);
    
    // Memory deallocation for student array
    int *i = (int*)malloc(sizeof(int));
    
    for (*i = 0; *i <= count; (*i)++)
        free(*(STU_ARR + *i));
    free(i);
    
    free(STU_ARR); 
    
    return 0;
}



