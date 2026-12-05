#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
// Data files use | as a separator. Do not put | or newlines inside a field.
std::string trim(std::string s) {
    const auto first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    return s.substr(first, s.find_last_not_of(" \t\r\n") - first + 1);
}
std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}
bool containsText(const std::string& text, const std::string& query) {
    return lower(text).find(lower(query)) != std::string::npos;
}
std::vector<std::string> split(const std::string& line, char delimiter = '|') {
    std::vector<std::string> result; std::size_t start = 0;
    while (true) {
        const auto end = line.find(delimiter, start);
        result.push_back(line.substr(start, end == std::string::npos ? end : end - start));
        if (end == std::string::npos) break;
        start = end + 1;
    }
    return result;
}
std::string join(const std::vector<std::string>& values, const std::string& delimiter) {
    std::string result;
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i) result += delimiter;
        result += values[i];
    }
    return result;
}
std::string readLine(const std::string& prompt) {
    std::cout << prompt; std::string value; std::getline(std::cin, value); return trim(value);
}
std::string readNonEmpty(const std::string& prompt) {
    while (true) {
        std::string value = readLine(prompt);
        if (!value.empty() && value.find('|') == std::string::npos) return value;
        std::cout << "Enter a non-empty value without the | character.\n";
    }
}
std::string readOptional(const std::string& prompt) {
    while (true) {
        std::string value = readLine(prompt);
        if (value.find('|') == std::string::npos) return value;
        std::cout << "The | character is not allowed. Try again.\n";
    }
}
int readInt(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        std::stringstream stream(readLine(prompt)); int value{}; char extra{};
        if ((stream >> value) && !(stream >> extra) && value >= minimum && value <= maximum) return value;
        std::cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
    }
}
std::string promptKeep(const std::string& label, const std::string& current) {
    std::cout << label << " [Enter keeps '" << current << "']: ";
    std::string value; std::getline(std::cin, value); value = trim(value);
    if (value.empty()) return current;
    if (value.find('|') != std::string::npos) {
        std::cout << "The | character is not allowed; keeping the old value.\n"; return current;
    }
    return value;
}
int toInt(const std::string& value, int fallback = 0) {
    try { return std::stoi(value); } catch (...) { return fallback; }
}
struct StudentInfo {
    int roll = 0;
    std::string registrationNo, name, nickname, bloodGroup, phone, email, hometown, previousCollege;
    std::vector<std::string> fields() const {
        return {std::to_string(roll), registrationNo, name, nickname, bloodGroup, phone, email, hometown, previousCollege};
    }
};
struct TeacherInfo {
    std::string name, designation, email, officePhone, office, research, profileUrl, status;
    std::vector<std::string> fields() const { return {name, designation, email, officePhone, office, research, profileUrl, status}; }
};
struct Course { std::string code, title; int credits = 3, capacity = 40; };
struct Enrollment { std::string registrationNo, courseCode; std::vector<int> marks; };
class Person {
protected:
    std::string id_, name_;
public:
    Person(std::string id = {}, std::string name = {}) : id_(std::move(id)), name_(std::move(name)) {}
    virtual ~Person() = default;
    virtual void display() const {
        std::cout << "Name: " << (name_.empty() ? "(name missing)" : name_)
                  << " | ID: " << id_ << '\n';
    }
};
class Student : virtual public Person {
    StudentInfo info_;
public:
    Student() : Person(), info_() {}
    explicit Student(StudentInfo info) : Person(info.registrationNo, info.name), info_(std::move(info)) {}
    const StudentInfo& info() const { return info_; }
    const std::string& registrationNo() const { return info_.registrationNo; }
    void update(StudentInfo info) {
        info_ = std::move(info); id_ = info_.registrationNo; name_ = info_.name;
    }
    void display() const override {
        Person::display();
        std::cout << "Roll: " << info_.roll << " | Nickname: " << info_.nickname << " | Blood group: " << info_.bloodGroup << '\n'
                  << "Phone: " << info_.phone << " | Email: " << info_.email << '\n'
                  << "Hometown: " << info_.hometown << " | Previous college: " << info_.previousCollege << '\n';
    }
};
class Employee : virtual public Person {
protected:
    std::string position_;
    double salary_;
public:
    Employee(std::string id = {}, std::string name = {}, std::string position = "Staff", double salary = -1.0)
        : Person(std::move(id), std::move(name)), position_(std::move(position)), salary_(salary) {}
    void display() const override {
        Person::display(); std::cout << "Position: " << position_;
        if (salary_ >= 0) std::cout << " | Salary: " << salary_;
        std::cout << '\n';
    }
};

class Teacher : public Employee {
    TeacherInfo info_;
public:
    Teacher() : Person(), Employee(), info_() {}
    explicit Teacher(TeacherInfo info)
        : Person(info.email.empty() ? info.name : info.email, info.name),
          Employee(info.email.empty() ? info.name : info.email, info.name, info.designation), info_(std::move(info)) {}
    const TeacherInfo& info() const { return info_; }
    void update(TeacherInfo info) {
        info_ = std::move(info); id_ = info_.email.empty() ? info_.name : info_.email;
        name_ = info_.name; position_ = info_.designation;
    }
    void display() const override {
        Person::display();
        std::cout << "Designation: " << info_.designation << " | Email: " << info_.email << '\n'
                  << "Office phone: " << info_.officePhone << " | Office: " << info_.office << '\n'
                  << "Research: " << info_.research << '\n' << "Status: " << info_.status << "\nProfile: " << info_.profileUrl << '\n';
    }
};

// Both Student and Employee virtually inherit Person, so this is a real diamond.
class TeachingAssistant : public Student, public Employee {
    std::string assignedCourse_;
public:
    TeachingAssistant(std::string id, std::string name, double salary, std::string course)
        : Person(id, name), Student(StudentInfo{0, id, name, "", "", "", "", "", ""}),
          Employee(id, name, "Teaching Assistant", salary), assignedCourse_(std::move(course)) {}
    void display() const override {
        Person::display();
        std::cout << "Roles: Student + Employee | Position: " << position_
                  << " | Salary: " << salary_ << " | Assigned course: " << assignedCourse_ << '\n';
    }
};

class GraduateStudent : public Student {
    std::string researchTopic_;
public:
    GraduateStudent(std::string id, std::string name, std::string topic)
        : Person(id, name), Student(StudentInfo{0, id, name, "", "", "", "", "", ""}), researchTopic_(std::move(topic)) {}
    void display() const override {
        Student::display();
        std::cout << "Research topic: " << researchTopic_ << '\n';
    }
};

class University {
    std::vector<Student> students_;
    std::vector<Teacher> teachers_;
    std::vector<Course> courses_;
    std::vector<Enrollment> enrollments_;
    const std::string studentsFile_ = "students.txt";
    const std::string teachersFile_ = "teachers.txt";
    const std::string coursesFile_ = "courses.txt";
    const std::string enrollmentsFile_ = "enrollments.txt";

    static bool isHeader(const std::string& line) {
        const std::string s = trim(line); return s.empty() || s[0] == '#';
    }
    static std::vector<std::string> readRecords(const std::string& filename) {
        std::ifstream file(filename); std::vector<std::string> lines; std::string line;
        while (std::getline(file, line)) if (!isHeader(line)) lines.push_back(line);
        return lines;
    }
    int courseIndex(const std::string& code) const {
        for (std::size_t i = 0; i < courses_.size(); ++i)
            if (lower(courses_[i].code) == lower(code)) return static_cast<int>(i);
        return -1;
    }
    int enrollmentIndex(const std::string& reg, const std::string& code) const {
        for (std::size_t i = 0; i < enrollments_.size(); ++i)
            if (lower(enrollments_[i].registrationNo) == lower(reg) && lower(enrollments_[i].courseCode) == lower(code))
                return static_cast<int>(i);
        return -1;
    }
    void saveStudents() const {
        std::ofstream file(studentsFile_, std::ios::trunc);
        file << "# roll|registration_no|name|nickname|blood_group|phone|email|hometown|previous_college\n";
        for (const auto& s : students_) file << join(s.info().fields(), "|") << '\n';
    }
    void saveTeachers() const {
        std::ofstream file(teachersFile_, std::ios::trunc);
        file << "# name|designation|email|office_phone|office|research|profile_url|status\n";
        for (const auto& t : teachers_) file << join(t.info().fields(), "|") << '\n';
    }
    void saveCourses() const {
        std::ofstream file(coursesFile_, std::ios::trunc); file << "# code|title|credits|capacity\n";
        for (const auto& c : courses_) file << c.code << '|' << c.title << '|' << c.credits << '|' << c.capacity << '\n';
    }
    void saveEnrollments() const {
        std::ofstream file(enrollmentsFile_, std::ios::trunc);
        file << "# registration_no|course_code|marks_comma_separated\n";
        for (const auto& e : enrollments_) {
            std::vector<std::string> marks;
            for (int mark : e.marks) marks.push_back(std::to_string(mark));
            file << e.registrationNo << '|' << e.courseCode << '|' << join(marks, ",") << '\n';
        }
    }
    static double gradePoint(double mark) {
        if (mark >= 80) return 4.00;
        if (mark >= 75) return 3.75;
        if (mark >= 70) return 3.50;
        if (mark >= 65) return 3.25;
        if (mark >= 60) return 3.00;
        if (mark >= 55) return 2.75;
        if (mark >= 50) return 2.50;
        if (mark >= 45) return 2.25;
        if (mark >= 40) return 2.00;
        return 0.00;
    }
public:
    University() { load(); }
    void load() {
        for (const auto& line : readRecords(studentsFile_)) {
            auto f = split(line);
            if (f.size() >= 9) {
                StudentInfo s{toInt(f[0]), f[1], f[2], f[3], f[4], f[5], f[6], f[7], f[8]};
                students_.emplace_back(std::move(s));
            }
        }
        for (const auto& line : readRecords(teachersFile_)) {
            auto f = split(line);
            if (f.size() >= 8) teachers_.emplace_back(TeacherInfo{f[0],f[1],f[2],f[3],f[4],f[5],f[6],f[7]});
        }
        for (const auto& line : readRecords(coursesFile_)) {
            auto f = split(line);
            if (f.size() >= 4) courses_.push_back({f[0],f[1],toInt(f[2],3),toInt(f[3],40)});
        }
        for (const auto& line : readRecords(enrollmentsFile_)) {
            auto f = split(line);
            if (f.size() < 2) continue;
            Enrollment e{f[0], f[1], {}};
            if (f.size() > 2 && !f[2].empty())
                for (const auto& mark : split(f[2], ',')) e.marks.push_back(toInt(mark, -1));
            e.marks.erase(std::remove_if(e.marks.begin(), e.marks.end(),
                [](int m) { return m < 0 || m > 100; }), e.marks.end());
            enrollments_.push_back(std::move(e));
        }
        // Create empty data files when a user starts with a fresh folder.
        if (!std::ifstream(studentsFile_)) saveStudents();
        if (!std::ifstream(teachersFile_)) saveTeachers();
        if (!std::ifstream(coursesFile_)) saveCourses();
        if (!std::ifstream(enrollmentsFile_)) saveEnrollments();
    }
    int studentIndex(const std::string& reg) const {
        for (std::size_t i = 0; i < students_.size(); ++i)
            if (lower(students_[i].registrationNo()) == lower(reg)) return static_cast<int>(i);
        return -1;
    }
    int teacherIndex(const std::string& nameOrEmail) const {
        for (std::size_t i = 0; i < teachers_.size(); ++i) {
            const auto& t = teachers_[i].info();
            if (containsText(t.name, nameOrEmail) || containsText(t.email, nameOrEmail))
                return static_cast<int>(i);
        }
        return -1;
    }
    const std::vector<Student>& students() const { return students_; }
    const std::vector<Teacher>& teachers() const { return teachers_; }
    const std::vector<Course>& courses() const { return courses_; }
    bool addStudent(StudentInfo info) {
        if (info.registrationNo.empty() || info.name.empty() || info.roll < 1 || studentIndex(info.registrationNo) >= 0) return false;
        for (const auto& s : students_) if (s.info().roll == info.roll) return false;
        students_.emplace_back(std::move(info)); saveStudents(); return true;
    }
    bool editStudent(const std::string& reg, StudentInfo info) {
        const int i = studentIndex(reg);
        if (i < 0 || info.name.empty()) return false;
        info.registrationNo = students_[i].info().registrationNo;
        info.roll = students_[i].info().roll;
        students_[i].update(std::move(info)); saveStudents(); return true;
    }
    bool deleteStudent(const std::string& reg) {
        const int i = studentIndex(reg);
        if (i < 0) return false;
        students_.erase(students_.begin() + i);
        enrollments_.erase(std::remove_if(enrollments_.begin(), enrollments_.end(),
            [&](const Enrollment& e) { return lower(e.registrationNo) == lower(reg); }), enrollments_.end());
        saveStudents(); saveEnrollments(); return true;
    }
    bool addTeacher(TeacherInfo info) {
        if (info.name.empty()) return false;
        for (const auto& t : teachers_)
            if (lower(t.info().name) == lower(info.name) || (!info.email.empty() && lower(t.info().email) == lower(info.email))) return false;
        teachers_.emplace_back(std::move(info)); saveTeachers(); return true;
    }
    bool editTeacher(const std::string& lookup, TeacherInfo info) {
        const int i = teacherIndex(lookup);
        if (i < 0 || info.name.empty()) return false;
        for (std::size_t j = 0; j < teachers_.size(); ++j)
            if (j != static_cast<std::size_t>(i) && (lower(teachers_[j].info().name) == lower(info.name) ||
                (!info.email.empty() && lower(teachers_[j].info().email) == lower(info.email)))) return false;
        teachers_[i].update(std::move(info)); saveTeachers(); return true;
    }
    bool deleteTeacher(const std::string& lookup) {
        const int i = teacherIndex(lookup);
        if (i < 0) return false;
        teachers_.erase(teachers_.begin() + i); saveTeachers(); return true;
    }
    bool addCourse(Course course) {
        if (course.code.empty() || course.title.empty() || course.credits < 1 || course.credits > 6 || course.capacity < 1 || courseIndex(course.code) >= 0) return false;
        courses_.push_back(std::move(course)); saveCourses(); return true;
    }
    bool editCourse(const std::string& code, Course course) {
        const int i = courseIndex(code);
        if (i < 0 || course.title.empty() || course.credits < 1 || course.credits > 6 || course.capacity < 1)
            return false;
        course.code = courses_[i].code;
        const auto currentCount = std::count_if(enrollments_.begin(), enrollments_.end(),
            [&](const Enrollment& e) { return lower(e.courseCode) == lower(code); });
        if (course.capacity < currentCount) return false;
        courses_[i] = std::move(course); saveCourses(); return true;
    }
    bool deleteCourse(const std::string& code) {
        const int i = courseIndex(code);
        if (i < 0) return false;
        courses_.erase(courses_.begin() + i);
        enrollments_.erase(std::remove_if(enrollments_.begin(), enrollments_.end(),
            [&](const Enrollment& e) { return lower(e.courseCode) == lower(code); }), enrollments_.end());
        saveCourses(); saveEnrollments(); return true;
    }
    bool enroll(const std::string& reg, const std::string& code) {
        if (studentIndex(reg) < 0) return false;
        const int c = courseIndex(code);
        if (c < 0 || enrollmentIndex(reg, code) >= 0) return false;
        const auto count = std::count_if(enrollments_.begin(), enrollments_.end(),
            [&](const Enrollment& e) { return lower(e.courseCode) == lower(code); });
        if (count >= courses_[c].capacity) return false;
        enrollments_.push_back({reg, courses_[c].code, {}}); saveEnrollments(); return true;
    }
    bool drop(const std::string& reg, const std::string& code) {
        const int i = enrollmentIndex(reg, code);
        if (i < 0) return false;
        enrollments_.erase(enrollments_.begin() + i); saveEnrollments(); return true;
    }
    bool addMark(const std::string& reg, const std::string& code, int mark) {
        const int i = enrollmentIndex(reg, code);
        if (i < 0 || mark < 0 || mark > 100) return false;
        enrollments_[i].marks.push_back(mark); saveEnrollments(); return true;
    }
    void showStudents() const {
        if (students_.empty()) { std::cout << "No students loaded.\n"; return; }
        for (const auto& s : students_) { std::cout << "-----------------------------\n"; s.display(); }
        std::cout << "Total student records: " << students_.size() << '\n';
    }
    void searchStudent(const std::string& query) const {
        bool found = false;
        for (const auto& s : students_) {
            const auto& d = s.info();
            if (containsText(d.name, query) || containsText(d.registrationNo, query) ||
                containsText(d.nickname, query) || containsText(d.email, query)) {
                s.display(); found = true; std::cout << "-----------------------------\n";
            }
        }
        if (!found) std::cout << "No matching student found.\n";
    }
    void showTeachers() const {
        if (teachers_.empty()) { std::cout << "No teachers loaded.\n"; return; }
        for (const auto& t : teachers_) { std::cout << "-----------------------------\n"; t.display(); }
        std::cout << "Total teacher records: " << teachers_.size() << '\n';
    }
    void searchTeacher(const std::string& query) const {
        bool found = false;
        for (const auto& t : teachers_) {
            const auto& d = t.info();
            if (containsText(d.name, query) || containsText(d.email, query) ||
                containsText(d.designation, query) || containsText(d.research, query)) {
                t.display(); found = true; std::cout << "-----------------------------\n";
            }
        }
        if (!found) std::cout << "No matching teacher found.\n";
    }
    void showCourses() const {
        if (courses_.empty()) { std::cout << "No courses added. Use option 12 to add one.\n"; return; }
        for (const auto& c : courses_) {
            const auto count = std::count_if(enrollments_.begin(), enrollments_.end(),
                [&](const Enrollment& e) { return lower(e.courseCode) == lower(c.code); });
            std::cout << c.code << " | " << c.title << " | Credits: " << c.credits
                      << " | Enrolled: " << count << '/' << c.capacity << '\n';
        }
    }
    void showGpa(const std::string& reg) const {
        const int si = studentIndex(reg);
        if (si < 0) { std::cout << "Student not found.\n"; return; }
        double weighted = 0.0, credits = 0.0;
        std::cout << "GPA report for " << students_[si].info().name << " (" << reg << ")\n";
        for (const auto& e : enrollments_) {
            if (lower(e.registrationNo) != lower(reg) || e.marks.empty()) continue;
            const int ci = courseIndex(e.courseCode);
            if (ci < 0) continue;
            double average = 0;
            for (int mark : e.marks) average += mark;
            average /= e.marks.size();
            const double gp = gradePoint(average);
            const int courseCredits = courses_[ci].credits;
            weighted += gp * courseCredits; credits += courseCredits;
            std::cout << courses_[ci].code << " - " << courses_[ci].title
                      << " | Average mark: " << average << " | Grade point: " << gp
                      << " | Credits: " << courseCredits << '\n';
        }
        if (credits == 0) std::cout << "No marked course enrollments yet.\n";
        else std::cout << "Credit-weighted GPA: " << weighted / credits
                       << "\nNote: This uses the sample scale documented in README.txt.\n";
    }
    void showSummary() const {
        std::cout << "\n=== KUET ECE Management Summary ===\n"
                  << "Department: Electronics and Communication Engineering\n"
                  << "Student records: " << students_.size() << "\nTeachers: " << teachers_.size()
                  << "\nCourses: " << courses_.size() << "\nEnrollments: " << enrollments_.size() << '\n';
        std::size_t incomplete = 0;
        for (const auto& s : students_) if (s.info().name.empty()) ++incomplete;
        if (incomplete) std::cout << "Incomplete source records requiring completion: " << incomplete << '\n';
        std::cout << "Data files: students.txt, teachers.txt, courses.txt, enrollments.txt\n";
    }
};

StudentInfo promptStudent() {
    StudentInfo s;
    s.roll = readInt("Roll number: ", 1, 1000000);
    s.registrationNo = readNonEmpty("Registration number: ");
    s.name = readNonEmpty("Full name: ");
    s.nickname = readOptional("Nickname (optional): ");
    s.bloodGroup = readOptional("Blood group (optional): ");
    s.phone = readOptional("Phone (optional): ");
    s.email = readOptional("Email (optional): ");
    s.hometown = readOptional("Hometown (optional): ");
    s.previousCollege = readOptional("Previous college (optional): ");
    return s;
}

TeacherInfo promptTeacher() {
    TeacherInfo t;
    t.name = readNonEmpty("Teacher name: ");
    t.designation = readNonEmpty("Designation: ");
    t.email = readOptional("KUET email: ");
    t.officePhone = readOptional("Office phone/extension: ");
    t.office = readOptional("Office/room: ");
    t.research = readOptional("Research interests (optional): ");
    t.profileUrl = readOptional("KUET profile URL (optional): ");
    t.status = readOptional("Status/source note (optional): ");
    return t;
}

void showDepartmentInfo() {
    std::ifstream file("department.txt");
    if (!file) { std::cout << "department.txt not found. Run the program from its project folder.\n"; return; }
    std::string line;
    while (std::getline(file, line)) std::cout << line << '\n';
}

void demonstrateOop() {
    std::vector<std::unique_ptr<Person>> people;
    people.push_back(std::make_unique<GraduateStudent>("GR-1001", "Nadia Example", "Machine Learning"));
    people.push_back(std::make_unique<TeachingAssistant>("TA-2001", "Hasan Example", 12000.0, "ECE 2104"));
    std::cout << "Runtime polymorphism via vector<unique_ptr<Person>>:\n";
    for (const auto& person : people) { person->display(); std::cout << "-----------------------------\n"; }
}

void showMenu() {
    std::cout << "\n===== KUET ECE MANAGEMENT SYSTEM =====\n"
              << "1. List students                 2. Search student\n"
              << "3. Add student                   4. Edit student\n"
              << "5. Delete student                6. List teachers\n"
              << "7. Search teacher                8. Add teacher\n"
              << "9. Edit teacher                  10. Delete teacher\n"
              << "11. Show KUET ECE profile         12. Add course\n"
              << "13. Edit course                  14. Delete course\n"
              << "15. List courses                 16. Enroll student\n"
              << "17. Drop enrollment              18. Add course mark\n"
              << "19. Show student GPA             20. Summary\n"
              << "21. OOP demos                     0. Save and exit\n";
}

int main() {
    University university;
    std::cout << "Loaded " << university.students().size() << " students and "
              << university.teachers().size() << " KUET ECE faculty records.\n"
              << "Edits are saved to the .txt files automatically.\n";
    while (true) {
        showMenu();
        const int choice = readInt("Choose: ", 0, 21);
        if (choice == 0) break;
        if (choice == 1) university.showStudents();
        else if (choice == 2) university.searchStudent(readNonEmpty("Name, registration no, nickname or email: "));
        else if (choice == 3) {
            if (university.addStudent(promptStudent())) std::cout << "Student saved to students.txt.\n";
            else std::cout << "Could not add student. Check name, roll and unique registration number.\n";
        } else if (choice == 4) {
            const std::string reg = readNonEmpty("Registration number to edit: ");
            const int i = university.studentIndex(reg);
            if (i < 0) { std::cout << "Student not found.\n"; continue; }
            const auto old = university.students()[i].info();
            StudentInfo updated = old;
            updated.name = promptKeep("Full name", old.name);
            updated.nickname = promptKeep("Nickname", old.nickname);
            updated.bloodGroup = promptKeep("Blood group", old.bloodGroup);
            updated.phone = promptKeep("Phone", old.phone);
            updated.email = promptKeep("Email", old.email);
            updated.hometown = promptKeep("Hometown", old.hometown);
            updated.previousCollege = promptKeep("Previous college", old.previousCollege);
            if (university.editStudent(reg, updated)) std::cout << "Student updated.\n";
            else std::cout << "Student update failed.\n";
        } else if (choice == 5) {
            const std::string reg = readNonEmpty("Registration number to delete: ");
            std::cout << (university.deleteStudent(reg) ? "Student and their enrollments deleted.\n" : "Student not found.\n");
        } else if (choice == 6) university.showTeachers();
        else if (choice == 7) university.searchTeacher(readNonEmpty("Teacher name, email, designation or research area: "));
        else if (choice == 8) {
            if (university.addTeacher(promptTeacher())) std::cout << "Teacher saved to teachers.txt.\n";
            else std::cout << "Could not add teacher; check the name/email is unique.\n";
        } else if (choice == 9) {
            const std::string key = readNonEmpty("Teacher name or email to edit: ");
            const int i = university.teacherIndex(key);
            if (i < 0) { std::cout << "Teacher not found.\n"; continue; }
            const auto old = university.teachers()[i].info();
            TeacherInfo updated = old;
            updated.name = promptKeep("Name", old.name);
            updated.designation = promptKeep("Designation", old.designation);
            updated.email = promptKeep("Email", old.email);
            updated.officePhone = promptKeep("Office phone", old.officePhone);
            updated.office = promptKeep("Office", old.office);
            updated.research = promptKeep("Research interests", old.research);
            updated.profileUrl = promptKeep("Profile URL", old.profileUrl);
            updated.status = promptKeep("Status/source note", old.status);
            std::cout << (university.editTeacher(key, updated) ? "Teacher updated.\n" : "Teacher update failed.\n");
        } else if (choice == 10) {
            const std::string key = readNonEmpty("Teacher name or email to delete: ");
            std::cout << (university.deleteTeacher(key) ? "Teacher deleted.\n" : "Teacher not found.\n");
        } else if (choice == 11) showDepartmentInfo();
        else if (choice == 12) {
            Course c;
            c.code = readNonEmpty("Course code: "); c.title = readNonEmpty("Course title: ");
            c.credits = readInt("Credits (1-6): ", 1, 6); c.capacity = readInt("Capacity: ", 1, 10000);
            std::cout << (university.addCourse(c) ? "Course added.\n" : "Could not add course. Check unique code/values.\n");
        } else if (choice == 13) {
            const std::string code = readNonEmpty("Course code to edit: ");
            bool found = false;
            for (const auto& old : university.courses()) if (lower(old.code) == lower(code)) {
                Course updated = old;
                updated.title = promptKeep("Title", old.title);
                updated.credits = readInt("Credits (1-6): ", 1, 6);
                updated.capacity = readInt("Capacity (must fit current enrollments): ", 1, 10000);
                std::cout << (university.editCourse(code, updated) ? "Course updated.\n" : "Course update failed.\n");
                found = true; break;
            }
            if (!found) std::cout << "Course not found.\n";
        } else if (choice == 14) {
            const std::string code = readNonEmpty("Course code to delete: ");
            std::cout << (university.deleteCourse(code) ? "Course and its enrollments deleted.\n" : "Course not found.\n");
        } else if (choice == 15) university.showCourses();
        else if (choice == 16) {
            const std::string reg = readNonEmpty("Student registration number: ");
            const std::string code = readNonEmpty("Course code: ");
            std::cout << (university.enroll(reg, code) ? "Enrollment saved.\n" : "Enrollment failed: check student/course, capacity, or duplicate enrollment.\n");
        } else if (choice == 17) {
            const std::string reg = readNonEmpty("Student registration number: ");
            const std::string code = readNonEmpty("Course code: ");
            std::cout << (university.drop(reg, code) ? "Enrollment dropped.\n" : "Enrollment not found.\n");
        } else if (choice == 18) {
            const std::string reg = readNonEmpty("Student registration number: ");
            const std::string code = readNonEmpty("Course code: ");
            const int mark = readInt("Mark (0-100): ", 0, 100);
            std::cout << (university.addMark(reg, code, mark) ? "Mark saved.\n" : "Mark not saved; student must be enrolled in this course.\n");
        } else if (choice == 19) university.showGpa(readNonEmpty("Student registration number: "));
        else if (choice == 20) university.showSummary();
        else if (choice == 21) demonstrateOop();
    }
    std::cout << "All changes are already saved to the text files. Goodbye.\n";
    return 0;
}
