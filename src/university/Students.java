package university;

public class Students {
String studentName;
final String studentId;
int year_of_study;
 double GPA;
 static final String universityName="Addis Ababa university";
 static int studentCount=0;
 static final double  passingGPA=2.5;
     static final double  maxGPA=4.0;
     static final double  minGPA=0.0;
    //int totalNumOfStudents;
    Students(String name,String id,int year,double gpa){
        studentName=name;
        studentId=id;
        year_of_study=year;
        if (gpa>=minGPA&&gpa<=maxGPA){
            GPA = gpa;
        }
        else{
            System.out.println("invalid gpa");
            GPA=0.0;
        }
        studentCount++;
    }
    void displayStudentInfo(){
        System.out.println("student name: "+ studentName);
        System.out.println("student ID: "+ studentId);
        System.out.println("year of study: "+ year_of_study);
        System.out.println("university name: "+universityName);

    }
    boolean hasPassed(){
       return GPA>=passingGPA;
    }
    static int getStudentCount(){
        return studentCount;
    }
    static void main(){
        Students s1=new Students("Daniel Desta",
                "ugr/7686/12",2029,3.796);
    Students s2=new Students("Dawit Tamrat",
            "ugr/2436/12",2027,1.76);
    s1.displayStudentInfo();
    s2.displayStudentInfo();
    System.out.println("Is Daniel passed? " + s1.hasPassed());
    System.out.println("Is Dawit passed? " + s2.hasPassed());
    System.out.println("the total numbers of students are:"+Students.getStudentCount());
}

}
