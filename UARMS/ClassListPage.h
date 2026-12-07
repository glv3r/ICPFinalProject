#pragma once

#include "models/Course.h"
#include "models/Faculty.h"
#include "models/Session.h"
#include "util/StringConvert.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class ClassListPage : public System::Windows::Forms::UserControl
    {
    public:
        ClassListPage(void)
        {
            InitializeComponent();
            this->cboCourse->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(
                System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left |
                System::Windows::Forms::AnchorStyles::Right);
            this->gridStudents->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(
                System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom |
                System::Windows::Forms::AnchorStyles::Left | System::Windows::Forms::AnchorStyles::Right);
            courseCodes = gcnew System::Collections::Generic::List<System::String^>();
        }

    private:
        System::Windows::Forms::Label^ lblCourse;
        System::Windows::Forms::ComboBox^ cboCourse;
        System::Windows::Forms::Label^ lblStatus;
        System::Windows::Forms::DataGridView^ gridStudents;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colStudentId;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colStudentName;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colYearGroup;
        System::Collections::Generic::List<System::String^>^ courseCodes;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->lblCourse = (gcnew System::Windows::Forms::Label());
            this->cboCourse = (gcnew System::Windows::Forms::ComboBox());
            this->lblStatus = (gcnew System::Windows::Forms::Label());
            this->gridStudents = (gcnew System::Windows::Forms::DataGridView());
            this->colStudentId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colStudentName = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colYearGroup = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridStudents))->BeginInit();
            this->SuspendLayout();

            this->lblCourse->AutoSize = true;
            this->lblCourse->Location = System::Drawing::Point(12, 15);
            this->lblCourse->Name = L"lblCourse";
            this->lblCourse->Text = L"Course";

            this->cboCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cboCourse->Location = System::Drawing::Point(62, 12);
            this->cboCourse->Name = L"cboCourse";
            this->cboCourse->Size = System::Drawing::Size(686, 21);
            this->cboCourse->TabIndex = 0;
            this->cboCourse->SelectedIndexChanged += gcnew System::EventHandler(this, &ClassListPage::CourseChanged);

            this->lblStatus->AutoSize = true;
            this->lblStatus->Location = System::Drawing::Point(12, 45);
            this->lblStatus->Name = L"lblStatus";

            this->gridStudents->AllowUserToAddRows = false;
            this->gridStudents->AllowUserToDeleteRows = false;
            this->gridStudents->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->gridStudents->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->gridStudents->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(3) {
                this->colStudentId, this->colStudentName, this->colYearGroup
            });
            this->gridStudents->Location = System::Drawing::Point(12, 67);
            this->gridStudents->MultiSelect = false;
            this->gridStudents->Name = L"gridStudents";
            this->gridStudents->ReadOnly = true;
            this->gridStudents->RowHeadersVisible = false;
            this->gridStudents->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->gridStudents->Size = System::Drawing::Size(736, 381);
            this->gridStudents->TabIndex = 1;

            this->colStudentId->HeaderText = L"Student ID";
            this->colStudentId->Name = L"colStudentId";
            this->colStudentName->FillWeight = 200;
            this->colStudentName->HeaderText = L"Student Name";
            this->colStudentName->Name = L"colStudentName";
            this->colYearGroup->HeaderText = L"Year Group";
            this->colYearGroup->Name = L"colYearGroup";

            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->Controls->Add(this->gridStudents);
            this->Controls->Add(this->lblStatus);
            this->Controls->Add(this->cboCourse);
            this->Controls->Add(this->lblCourse);
            this->Name = L"ClassListPage";
            this->Size = System::Drawing::Size(760, 460);
            this->Load += gcnew System::EventHandler(this, &ClassListPage::ClassListPage_Load);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridStudents))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void LoadLecturer(Faculty& lecturer)
        {
            if (!Session::isSignedIn() || Session::current().getRole() != "FACULTY" ||
                !Faculty::findByPersonId(Session::current().getPersonId(), lecturer)) {
                throw std::runtime_error("Sign in as a lecturer to view class lists.");
            }
        }

        void ClassListPage_Load(System::Object^, System::EventArgs^)
        {
            if (this->DesignMode ||
                System::ComponentModel::LicenseManager::UsageMode == System::ComponentModel::LicenseUsageMode::Designtime) {
                return;
            }

            try {
                Faculty lecturer;
                LoadLecturer(lecturer);
                const auto courses = Course::findByLecturer(lecturer.getStaffId());
                cboCourse->Items->Clear();
                courseCodes->Clear();
                gridStudents->Rows->Clear();

                for (const Course& course : courses) {
                    const std::string code = course.getCourseCode();
                    courseCodes->Add(toManaged(code));
                    cboCourse->Items->Add(toManaged(code + " - " + course.getTitle()));
                }
                if (courses.empty()) {
                    lblStatus->Text = L"No courses are assigned to you.";
                } else {
                    cboCourse->SelectedIndex = 0;
                }
            }
            catch (const std::exception& ex) {
                lblStatus->Text = L"Could not load courses.";
                MessageBox::Show(toManaged(ex.what()), L"Class List", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void CourseChanged(System::Object^, System::EventArgs^)
        {
            const int index = cboCourse->SelectedIndex;
            if (courseCodes == nullptr || index < 0 || index >= courseCodes->Count) {
                return;
            }

            gridStudents->Rows->Clear();
            try {
                Faculty lecturer;
                LoadLecturer(lecturer);
                const auto students = lecturer.viewClassList(toStd(courseCodes[index]));
                for (const Student& student : students) {
                    gridStudents->Rows->Add(
                        toManaged(student.getStudentId()),
                        toManaged(student.getFullName()),
                        toManaged(std::to_string(student.getYearGroup())));
                }
                lblStatus->Text = students.empty()
                    ? toManaged("No students are enrolled in this course.")
                    : toManaged("Enrolled students: " + std::to_string(students.size()));
            }
            catch (const std::exception& ex) {
                lblStatus->Text = L"Could not load the class list.";
                MessageBox::Show(toManaged(ex.what()), L"Class List", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    };
}
