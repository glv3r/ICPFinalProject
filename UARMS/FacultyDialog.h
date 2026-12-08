#pragma once
// FacultyDialog.h - screen 12: add or edit a faculty member.
// Built in code (no designer). Set editStaffId before ShowDialog() to edit; leave it empty to add.

#include "models/Faculty.h"
#include "models/Department.h"
#include "models/AdminStaff.h"
#include "models/Session.h"
#include "util/StringConvert.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class FacultyDialog : public System::Windows::Forms::Form
    {
    public:
        String^ editStaffId;   // empty = adding a new faculty member

        FacultyDialog(void)
        {
            departmentIds = gcnew System::Collections::Generic::List<int>();
            BuildUi();
        }

    private:
        TextBox^ txtFirstName;
        TextBox^ txtLastName;
        DateTimePicker^ dtpDateOfBirth;
        ComboBox^ cboGender;
        TextBox^ txtNationality;
        TextBox^ txtEmail;
        TextBox^ txtPhone;
        TextBox^ txtAddress;
        TextBox^ txtStaffId;
        ComboBox^ cboDepartment;
        ComboBox^ cboRank;
        DateTimePicker^ dtpHireDate;
        TextBox^ txtQualification;
        TextBox^ txtSpecialization;
        Button^ btnSave;
        Button^ btnCancel;
        System::Collections::Generic::List<int>^ departmentIds;   // matches cboDepartment's items

        // ---------- building the window ----------

        void AddHeading(TableLayoutPanel^ table, String^ text)
        {
            Label^ heading = gcnew Label();
            heading->Text = text;
            heading->AutoSize = true;
            heading->Font = gcnew System::Drawing::Font(this->Font, System::Drawing::FontStyle::Bold);
            heading->Margin = System::Windows::Forms::Padding(3, 14, 3, 4);
            int row = table->RowCount;
            table->RowCount = row + 1;
            table->RowStyles->Add(gcnew RowStyle(SizeType::AutoSize));
            table->Controls->Add(heading, 0, row);
            table->SetColumnSpan(heading, 2);
        }

        void AddRow(TableLayoutPanel^ table, String^ text, Control^ control)
        {
            Label^ label = gcnew Label();
            label->Text = text;
            label->AutoSize = true;
            label->Anchor = AnchorStyles::Left;
            control->Anchor = static_cast<AnchorStyles>(AnchorStyles::Left | AnchorStyles::Right);
            int row = table->RowCount;
            table->RowCount = row + 1;
            table->RowStyles->Add(gcnew RowStyle(SizeType::AutoSize));
            table->Controls->Add(label, 0, row);
            table->Controls->Add(control, 1, row);
        }

        static ComboBox^ MakeList(array<String^>^ items)
        {
            ComboBox^ list = gcnew ComboBox();
            list->DropDownStyle = ComboBoxStyle::DropDownList;
            if (items != nullptr) {
                for each(String ^ item in items) list->Items->Add(item);
            }
            return list;
        }

        static DateTimePicker^ MakeDate()
        {
            DateTimePicker^ picker = gcnew DateTimePicker();
            picker->Format = DateTimePickerFormat::Short;
            return picker;
        }

        void BuildUi()
        {
            this->Text = L"Add Faculty Member";
            this->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;
            this->ClientSize = System::Drawing::Size(520, 600);

            TableLayoutPanel^ table = gcnew TableLayoutPanel();
            table->Dock = DockStyle::Fill;
            table->AutoScroll = true;
            table->Padding = System::Windows::Forms::Padding(12, 4, 12, 4);
            table->ColumnCount = 2;
            table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::AutoSize));
            table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100));

            txtFirstName = gcnew TextBox();
            txtLastName = gcnew TextBox();
            dtpDateOfBirth = MakeDate();
            cboGender = MakeList(gcnew array<String^> { L"Male", L"Female" });
            txtNationality = gcnew TextBox();
            txtEmail = gcnew TextBox();
            txtPhone = gcnew TextBox();
            txtAddress = gcnew TextBox();
            txtAddress->Multiline = true;
            txtAddress->Height = 48;
            txtStaffId = gcnew TextBox();
            txtStaffId->ReadOnly = true;
            cboDepartment = MakeList(nullptr);
            cboRank = MakeList(gcnew array<String^> {
                L"Lecturer", L"Senior Lecturer", L"Assistant Professor", L"Associate Professor", L"Professor" });
            dtpHireDate = MakeDate();
            txtQualification = gcnew TextBox();
            txtSpecialization = gcnew TextBox();

            AddHeading(table, L"Personal Information");
            AddRow(table, L"First name: *", txtFirstName);
            AddRow(table, L"Last name: *", txtLastName);
            AddRow(table, L"Date of birth:", dtpDateOfBirth);
            AddRow(table, L"Gender:", cboGender);
            AddRow(table, L"Nationality:", txtNationality);
            AddHeading(table, L"Contact Information");
            AddRow(table, L"Email:", txtEmail);
            AddRow(table, L"Phone:", txtPhone);
            AddRow(table, L"Address:", txtAddress);
            AddHeading(table, L"Employment");
            AddRow(table, L"Staff ID:", txtStaffId);
            AddRow(table, L"Department: *", cboDepartment);
            AddRow(table, L"Rank: *", cboRank);
            AddRow(table, L"Hire date:", dtpHireDate);
            AddHeading(table, L"Qualifications");
            AddRow(table, L"Highest qualification:", txtQualification);
            AddRow(table, L"Specialization:", txtSpecialization);

            FlowLayoutPanel^ buttons = gcnew FlowLayoutPanel();
            buttons->Dock = DockStyle::Bottom;
            buttons->FlowDirection = FlowDirection::RightToLeft;
            buttons->Height = 46;
            buttons->Padding = System::Windows::Forms::Padding(8);
            btnCancel = gcnew Button();
            btnCancel->Text = L"Cancel";
            btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            btnSave = gcnew Button();
            btnSave->Text = L"Save";
            btnSave->Click += gcnew EventHandler(this, &FacultyDialog::SaveClicked);
            buttons->Controls->Add(btnCancel);   // right-to-left: Cancel on the far right
            buttons->Controls->Add(btnSave);

            this->Controls->Add(table);          // added first = fills what's left
            this->Controls->Add(buttons);
            this->AcceptButton = btnSave;
            this->CancelButton = btnCancel;
            this->Load += gcnew EventHandler(this, &FacultyDialog::DialogLoad);
        }

        // ---------- data ----------

        static DateTime ToDate(const std::string& text)
        {
            return text.empty() ? DateTime::Today : DateTime::Parse(toManaged(text));
        }

        static std::string FromDate(DateTime date)
        {
            return toStd(date.ToString("yyyy-MM-dd"));
        }

        void DialogLoad(Object^, EventArgs^)
        {
            try {
                cboDepartment->Items->Clear();
                departmentIds->Clear();
                for (const Department& d : Department::findAll()) {
                    cboDepartment->Items->Add(toManaged(d.getName()));
                    departmentIds->Add(d.getDepartmentId());
                }
                dtpDateOfBirth->MaxDate = DateTime::Today;

                if (String::IsNullOrEmpty(editStaffId)) {
                    txtStaffId->Text = L"(generated on save)";
                    cboGender->SelectedIndex = 0;
                    cboRank->SelectedIndex = 0;
                    dtpDateOfBirth->Value = DateTime::Today.AddYears(-35);
                    if (cboDepartment->Items->Count > 0) cboDepartment->SelectedIndex = 0;
                    return;
                }

                this->Text = L"Edit Faculty Member";
                Faculty f;
                if (!Faculty::findById(toStd(editStaffId), f)) {
                    MessageBox::Show(L"Faculty member not found.");
                    this->Close();
                    return;
                }
                txtStaffId->Text = toManaged(f.getStaffId());
                txtFirstName->Text = toManaged(f.getFirstName());
                txtLastName->Text = toManaged(f.getLastName());
                dtpDateOfBirth->Value = ToDate(f.getDateOfBirth());
                cboGender->SelectedItem = toManaged(f.getGender());
                txtNationality->Text = toManaged(f.getNationality());
                txtEmail->Text = toManaged(f.getEmail());
                txtPhone->Text = toManaged(f.getPhone());
                txtAddress->Text = toManaged(f.getAddress());
                cboDepartment->SelectedIndex = departmentIds->IndexOf(f.getDepartmentId());
                cboRank->SelectedItem = toManaged(f.getRank());
                dtpHireDate->Value = ToDate(f.getHireDate());
                txtQualification->Text = toManaged(f.getHighestQualification());
                txtSpecialization->Text = toManaged(f.getSpecialization());
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            catch (Exception^ ex) {
                MessageBox::Show(ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void SaveClicked(Object^, EventArgs^)
        {
            try {
                bool editing = !String::IsNullOrEmpty(editStaffId);
                Faculty f;
                if (editing) Faculty::findById(toStd(editStaffId), f);   // keeps personId and staffId

                f.setFirstName(toStd(txtFirstName->Text->Trim()));
                f.setLastName(toStd(txtLastName->Text->Trim()));
                f.setDateOfBirth(FromDate(dtpDateOfBirth->Value));
                f.setGender(toStd(cboGender->Text));
                f.setNationality(toStd(txtNationality->Text->Trim()));
                f.setEmail(toStd(txtEmail->Text->Trim()));
                f.setPhone(toStd(txtPhone->Text->Trim()));
                f.setAddress(toStd(txtAddress->Text->Trim()));
                int di = cboDepartment->SelectedIndex;
                f.setDepartmentId(di >= 0 && di < departmentIds->Count ? departmentIds[di] : 0);
                f.setRank(toStd(cboRank->Text));
                f.setHireDate(FromDate(dtpHireDate->Value));
                f.setHighestQualification(toStd(txtQualification->Text->Trim()));
                f.setSpecialization(toStd(txtSpecialization->Text->Trim()));

                AdminStaff admin;
                AdminStaff::findByPersonId(Session::current().getPersonId(), admin);
                if (editing) {
                    admin.updateFaculty(f);
                }
                else {
                    admin.addFaculty(f);
                    MessageBox::Show(toManaged("Saved with staff ID " + f.getStaffId() +
                        ".\n\nTheir username and first password are both " + f.getStaffId() + "."),
                        L"Faculty member added", MessageBoxButtons::OK, MessageBoxIcon::Information);
                }
                this->DialogResult = System::Windows::Forms::DialogResult::OK;
                this->Close();
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Cannot save", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
            catch (Exception^ ex) {
                MessageBox::Show(ex->Message, L"Cannot save", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
        }
    };
}