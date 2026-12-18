STUDENT MANAGEMENT SYSTEM - DATA FILES
=======================================

Place ALL .txt files in the SAME folder as the compiled program (.exe).

FILES INCLUDED
--------------
1. admin_login_info.txt    Admin username and password
2. student_login_info.txt  100 student login accounts
3. faculty_login_info.txt  20 faculty login accounts
4. students.txt            100 student profiles and enrolled courses
5. faculty.txt             20 faculty profiles
6. courses.txt             Faculty-to-course assignments
7. marks.txt               Quiz, midterm, final marks and grades
8. fees.txt                Student fee payment status
9. attendance.txt          Sample attendance history; new sessions append here

DEMO LOGIN
----------
ADMIN
  Username: admin
  Password: admin123

FACULTY
  Username: LIZN
  Password: 1001

STUDENT
  Username: 1001
  Password: Stu@1001
  Student ID when prompted: 1001

More accounts:
- Student usernames: 1001 through 1100
- Student password: Stu@ followed by the student ID
- Faculty usernames: LIZN, AHRF, NRO, MSRB, FZRN, MDHS, SDIS, TRAH,
  NBSL, RZKR, SHMA, IMHS, AFCH, MTAL, FHKH, ARFR, SMKB, SFAM, NFMD, KMUD
- Faculty passwords: 1001 through 1020 respectively

IMPORTANT
---------
- Keep the file names unchanged.
- Do not add headings or extra columns to the machine-readable files.
- Run the program with these files as its working directory.
- The code uses Windows-specific <windows.h> and system("cls"), so compile
  with a Windows C compiler such as MinGW-w64 / Code::Blocks on Windows.
- The current program's faculty login checks credentials, then displays a
  faculty selection list. It does not automatically restrict the selection
  to the faculty account used to log in.
- The current student login checks username/password, then asks for Student ID.
  Use the matching ID for the username entered.
