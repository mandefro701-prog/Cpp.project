/*package studentPackage;

class Student{
    String student_name,university_name;
    static String StudentId;
    int year_of_study;
    final static double passing_GPA=2.0;
    final static double Max_GPA=4.0,Min_GPA=0.0;
    Double GPA;
    Student(String name,String uni_name,String Id,Double GPA){
            student_name=name;
            university_name=uni_name;
            StudentId=Id;
          this.GPA=GPA;
    }
    void displayStudentInfo(){
        System.out.println("Student name is "+ student_name);
        System.out.println("Student ID is "+ StudentId);
        System.out.println("Year of study is "+ year_of_study);
        System.out.println("University name is "+ university_name);
        System.out.println("Student GPA is "+ GPA);
    }
    void passingStatus(Double GPA,Double Max_GPA,Double Min_GPA,Double passing_GPA){
        if (GPA> Max_GPA || GPA<Min_GPA){
            System.out.println("Invalid GPA");
        }
        else if(GPA>=passing_GPA){
            System.out.println("Congratulations, you have passed.");
        }
        else{
            System.out.println("We are sorry to inform you that you have failed.");
        }
    }

}
public class main {
    Student student1=new Student("Abiy","AAU","2023",3.5);
    Student student2=new Student("Mandefro","AAU","2023",4.0);
    student1.displayStudentInfo();
    student2.displayStudentInfo();
}*/
