#pragma once
#include "models/ReportGenerator.h"
#include "models/Session.h"
#include "util/StringConvert.h"
#include "util/TextUtil.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class TranscriptPage : public System::Windows::Forms::UserControl
    {
    public:
        TranscriptPage(void)
        {
            InitializeComponent();
            studentIds = gcnew System::Collections::Generic::List<System::String^>();
            auto horizontal = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
            cboStudent->Anchor = static_cast<AnchorStyles>(horizontal);
            gridTranscript->Anchor = static_cast<AnchorStyles>(horizontal | AnchorStyles::Bottom);
        }

    private:
        System::Windows::Forms::Label^ lblStudent;
        System::Windows::Forms::ComboBox^ cboStudent;
        System::Windows::Forms::Label^ lblIdentity;
        System::Windows::Forms::Label^ lblSummary;
        System::Windows::Forms::DataGridView^ gridTranscript;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colSemester;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colCode;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colTitle;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colCredits;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colGrade;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colPoints;
        System::Collections::Generic::List<System::String^>^ studentIds;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->lblStudent = (gcnew System::Windows::Forms::Label());
            this->cboStudent = (gcnew System::Windows::Forms::ComboBox());
            this->lblIdentity = (gcnew System::Windows::Forms::Label());
            this->lblSummary = (gcnew System::Windows::Forms::Label());
            this->gridTranscript = (gcnew System::Windows::Forms::DataGridView());
            this->colSemester = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colCode = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colTitle = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colCredits = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colGrade = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colPoints = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridTranscript))->BeginInit();
            this->SuspendLayout();

            this->lblStudent->AutoSize = true;
            this->lblStudent->Location = System::Drawing::Point(12, 15);
            this->lblStudent->Name = L"lblStudent";
            this->lblStudent->Text = L"Student";
            this->cboStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cboStudent->Location = System::Drawing::Point(70, 12);
            this->cboStudent->Name = L"cboStudent";
            this->cboStudent->Size = System::Drawing::Size(678, 21);
            this->cboStudent->TabIndex = 0;
            this->cboStudent->SelectedIndexChanged += gcnew System::EventHandler(this, &TranscriptPage::StudentChanged);

            this->lblIdentity->AutoSize = true;
            this->lblIdentity->Location = System::Drawing::Point(12, 45);
            this->lblIdentity->Name = L"lblIdentity";
            this->lblSummary->AutoSize = true;
            this->lblSummary->Location = System::Drawing::Point(12, 68);
            this->lblSummary->Name = L"lblSummary";

            this->gridTranscript->AllowUserToAddRows = false;
            this->gridTranscript->AllowUserToDeleteRows = false;
            this->gridTranscript->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->gridTranscript->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->gridTranscript->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(6) {
                this->colSemester, this->colCode, this->colTitle, this->colCredits, this->colGrade, this->colPoints
            });
            this->gridTranscript->Location = System::Drawing::Point(12, 94);
            this->gridTranscript->MultiSelect = false;
            this->gridTranscript->Name = L"gridTranscript";
            this->gridTranscript->ReadOnly = true;
            this->gridTranscript->RowHeadersVisible = false;
            this->gridTranscript->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->gridTranscript->Size = System::Drawing::Size(736, 354);
            this->gridTranscript->TabIndex = 1;

            this->colSemester->Name = L"colSemester";
            this->colSemester->HeaderText = L"Semester";
            this->colSemester->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colCode->Name = L"colCode";
            this->colCode->HeaderText = L"Course Code";
            this->colCode->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colTitle->Name = L"colTitle";
            this->colTitle->HeaderText = L"Course Title";
            this->colTitle->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colCredits->Name = L"colCredits";
            this->colCredits->HeaderText = L"Credits";
            this->colCredits->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colGrade->Name = L"colGrade";
            this->colGrade->HeaderText = L"Grade";
            this->colGrade->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colPoints->Name = L"colPoints";
            this->colPoints->HeaderText = L"Grade Points";
            this->colPoints->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colSemester->FillWeight = 135;
            this->colTitle->FillWeight = 200;

            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->Controls->Add(this->gridTranscript);
            this->Controls->Add(this->lblSummary);
            this->Controls->Add(this->lblIdentity);
            this->Controls->Add(this->cboStudent);
            this->Controls->Add(this->lblStudent);
            this->Name = L"TranscriptPage";
            this->Size = System::Drawing::Size(760, 460);
            this->Load += gcnew System::EventHandler(this, &TranscriptPage::TranscriptPage_Load);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridTranscript))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void TranscriptPage_Load(System::Object^, System::EventArgs^)
        {
            if (this->DesignMode ||
                System::ComponentModel::LicenseManager::UsageMode == System::ComponentModel::LicenseUsageMode::Designtime) {
                return;
            }

            try {
                if (!Session::isSignedIn()) {
                    throw std::runtime_error("Sign in to view a transcript.");
                }
                const std::string role = Session::current().getRole();
                if (role == "ADMIN") {
                    cboStudent->Items->Clear();
                    studentIds->Clear();
                    for (const Student& student : Student::findAll()) {
                        const std::string id = student.getStudentId();
                        studentIds->Add(toManaged(id));
                        cboStudent->Items->Add(toManaged(id + " - " + student.getFullName()));
                    }
                    lblSummary->Text = studentIds->Count == 0
                        ? toManaged("No student records are available.")
                        : toManaged("Select a student to view their transcript.");
                } else if (role == "STUDENT") {
                    lblStudent->Visible = false;
                    cboStudent->Visible = false;
                    Student student;
                    if (!Student::findByPersonId(Session::current().getPersonId(), student)) {
                        throw std::runtime_error("No student record is linked to this account.");
                    }
                    ShowTranscript(student.getStudentId());
                } else {
                    throw std::runtime_error("This account cannot view transcripts.");
                }
            }
            catch (const std::exception& ex) {
                ShowError(ex);
            }
        }

        void StudentChanged(System::Object^, System::EventArgs^)
        {
            const int index = cboStudent->SelectedIndex;
            if (studentIds == nullptr || index < 0 || index >= studentIds->Count ||
                !Session::isSignedIn() || Session::current().getRole() != "ADMIN") {
                return;
            }
            try {
                ShowTranscript(toStd(studentIds[index]));
            }
            catch (const std::exception& ex) {
                ShowError(ex);
            }
        }

        void ShowTranscript(const std::string& studentId)
        {
            gridTranscript->Rows->Clear();
            lblIdentity->Text = String::Empty;
            lblSummary->Text = String::Empty;
            const Transcript transcript = ReportGenerator().generateTranscript(studentId);
            std::string identity = transcript.student.getFullName() + " (" + studentId + ")";
            if (!transcript.programmeName.empty()) {
                identity += " - " + transcript.programmeName;
            }
            lblIdentity->Text = toManaged(identity);
            if (transcript.semesters.empty()) {
                lblSummary->Text = L"No graded courses are available.";
                return;
            }

            for (const TranscriptSemester& semester : transcript.semesters) {
                const std::string term = semester.academicYear + " / " + std::to_string(semester.semester);
                for (const TranscriptLine& line : semester.lines) {
                    gridTranscript->Rows->Add(toManaged(term), toManaged(line.courseCode), toManaged(line.title),
                        toManaged(std::to_string(line.creditHours)), toManaged(line.letterGrade),
                        toManaged(formatNumber(line.gradePoint, 1)));
                }
                const int summaryRow = gridTranscript->Rows->Add(toManaged(term), toManaged(""),
                    toManaged("Semester total"), toManaged(std::to_string(semester.credits)),
                    toManaged("GPA"), toManaged(formatNumber(semester.gpa, 2)));
                gridTranscript->Rows[summaryRow]->DefaultCellStyle->BackColor = System::Drawing::SystemColors::ControlLight;
            }
            gridTranscript->ClearSelection();
            lblSummary->Text = toManaged(
                "Credits graded: " + std::to_string(transcript.totalCredits) +
                "   |   CGPA: " + formatNumber(transcript.cgpa, 2) +
                "   |   Degree class: " + transcript.degreeClass);
        }

        void ShowError(const std::exception& ex)
        {
            MessageBox::Show(toManaged(ex.what()), L"Transcript", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    };
}
