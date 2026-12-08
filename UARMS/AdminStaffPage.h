#pragma once
// AdminStaffPage.h - list, add, edit and delete admin staff. Built in code (no designer).
//   AdminStaffDialog - add / edit one admin staff member
//   AdminStaffPage   - the list, with a toolbar and a details panel

#include "models/AdminStaff.h"
#include "models/Session.h"
#include "util/StringConvert.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    // ======================= Add / edit dialog =======================
    public ref class AdminStaffDialog : public System::Windows::Forms::Form
    {
    public:
        String^ editStaffId;   // empty = adding

        AdminStaffDialog(void)
        {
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
        TextBox^ txtPosition;
        TextBox^ txtOffice;
        DateTimePicker^ dtpHireDate;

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

        void BuildUi()
        {
            this->Text = L"Add Admin Staff Member";
            this->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;
            this->ClientSize = System::Drawing::Size(500, 520);

            TableLayoutPanel^ table = gcnew TableLayoutPanel();
            table->Dock = DockStyle::Fill;
            table->AutoScroll = true;
            table->Padding = System::Windows::Forms::Padding(12, 4, 12, 4);
            table->ColumnCount = 2;
            table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::AutoSize));
            table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100));

            txtFirstName = gcnew TextBox();
            txtLastName = gcnew TextBox();
            dtpDateOfBirth = gcnew DateTimePicker();
            dtpDateOfBirth->Format = DateTimePickerFormat::Short;
            cboGender = gcnew ComboBox();
            cboGender->DropDownStyle = ComboBoxStyle::DropDownList;
            cboGender->Items->Add(L"Male");
            cboGender->Items->Add(L"Female");
            txtNationality = gcnew TextBox();
            txtEmail = gcnew TextBox();
            txtPhone = gcnew TextBox();
            txtAddress = gcnew TextBox();
            txtAddress->Multiline = true;
            txtAddress->Height = 48;
            txtStaffId = gcnew TextBox();
            txtStaffId->ReadOnly = true;
            txtPosition = gcnew TextBox();
            txtOffice = gcnew TextBox();
            dtpHireDate = gcnew DateTimePicker();
            dtpHireDate->Format = DateTimePickerFormat::Short;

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
            AddRow(table, L"Position: *", txtPosition);
            AddRow(table, L"Office:", txtOffice);
            AddRow(table, L"Hire date:", dtpHireDate);

            FlowLayoutPanel^ buttons = gcnew FlowLayoutPanel();
            buttons->Dock = DockStyle::Bottom;
            buttons->FlowDirection = FlowDirection::RightToLeft;
            buttons->Height = 46;
            buttons->Padding = System::Windows::Forms::Padding(8);
            Button^ btnCancel = gcnew Button();
            btnCancel->Text = L"Cancel";
            btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            Button^ btnSave = gcnew Button();
            btnSave->Text = L"Save";
            btnSave->Click += gcnew EventHandler(this, &AdminStaffDialog::SaveClicked);
            buttons->Controls->Add(btnCancel);
            buttons->Controls->Add(btnSave);

            this->Controls->Add(table);
            this->Controls->Add(buttons);
            this->AcceptButton = btnSave;
            this->CancelButton = btnCancel;
            this->Load += gcnew EventHandler(this, &AdminStaffDialog::DialogLoad);
        }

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
                dtpDateOfBirth->MaxDate = DateTime::Today;
                if (String::IsNullOrEmpty(editStaffId)) {
                    txtStaffId->Text = L"(generated on save)";
                    cboGender->SelectedIndex = 0;
                    dtpDateOfBirth->Value = DateTime::Today.AddYears(-30);
                    return;
                }
                this->Text = L"Edit Admin Staff Member";
                AdminStaff a;
                if (!AdminStaff::findById(toStd(editStaffId), a)) {
                    MessageBox::Show(L"Admin staff member not found.");
                    this->Close();
                    return;
                }
                txtStaffId->Text = toManaged(a.getStaffId());
                txtFirstName->Text = toManaged(a.getFirstName());
                txtLastName->Text = toManaged(a.getLastName());
                dtpDateOfBirth->Value = ToDate(a.getDateOfBirth());
                cboGender->SelectedItem = toManaged(a.getGender());
                txtNationality->Text = toManaged(a.getNationality());
                txtEmail->Text = toManaged(a.getEmail());
                txtPhone->Text = toManaged(a.getPhone());
                txtAddress->Text = toManaged(a.getAddress());
                txtPosition->Text = toManaged(a.getPosition());
                txtOffice->Text = toManaged(a.getOffice());
                dtpHireDate->Value = ToDate(a.getHireDate());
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
                AdminStaff a;
                if (editing) AdminStaff::findById(toStd(editStaffId), a);   // keeps personId and staffId

                a.setFirstName(toStd(txtFirstName->Text->Trim()));
                a.setLastName(toStd(txtLastName->Text->Trim()));
                a.setDateOfBirth(FromDate(dtpDateOfBirth->Value));
                a.setGender(toStd(cboGender->Text));
                a.setNationality(toStd(txtNationality->Text->Trim()));
                a.setEmail(toStd(txtEmail->Text->Trim()));
                a.setPhone(toStd(txtPhone->Text->Trim()));
                a.setAddress(toStd(txtAddress->Text->Trim()));
                a.setPosition(toStd(txtPosition->Text->Trim()));
                a.setOffice(toStd(txtOffice->Text->Trim()));
                a.setHireDate(FromDate(dtpHireDate->Value));

                AdminStaff me;
                AdminStaff::findByPersonId(Session::current().getPersonId(), me);
                if (editing) {
                    me.updateAdminStaff(a);
                }
                else {
                    me.addAdminStaff(a);
                    MessageBox::Show(toManaged("Saved with staff ID " + a.getStaffId() +
                        ".\n\nTheir username and first password are both " + a.getStaffId() + "."),
                        L"Admin staff member added", MessageBoxButtons::OK, MessageBoxIcon::Information);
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

    // ======================= The page =======================
    public ref class AdminStaffPage : public System::Windows::Forms::UserControl
    {
    public:
        AdminStaffPage(void)
        {
            BuildUi();
        }

    private:
        ToolStripTextBox^ txtSearch;
        DataGridView^ gridAdmins;
        TextBox^ txtDetails;

        void AddButton(ToolStrip^ tools, String^ text, EventHandler^ onClick)
        {
            ToolStripButton^ button = gcnew ToolStripButton(text);
            button->DisplayStyle = ToolStripItemDisplayStyle::Text;
            button->Click += onClick;
            tools->Items->Add(button);
        }

        void BuildUi()
        {
            this->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);

            ToolStrip^ tools = gcnew ToolStrip();
            tools->GripStyle = ToolStripGripStyle::Hidden;
            AddButton(tools, L"New Admin Staff", gcnew EventHandler(this, &AdminStaffPage::NewClicked));
            AddButton(tools, L"Edit", gcnew EventHandler(this, &AdminStaffPage::EditClicked));
            AddButton(tools, L"Delete", gcnew EventHandler(this, &AdminStaffPage::DeleteClicked));
            tools->Items->Add(gcnew ToolStripSeparator());
            AddButton(tools, L"Refresh", gcnew EventHandler(this, &AdminStaffPage::RefreshClicked));
            tools->Items->Add(gcnew ToolStripSeparator());
            tools->Items->Add(gcnew ToolStripLabel(L"Search:"));
            txtSearch = gcnew ToolStripTextBox();
            txtSearch->Size = System::Drawing::Size(180, 25);
            txtSearch->TextChanged += gcnew EventHandler(this, &AdminStaffPage::RefreshClicked);
            tools->Items->Add(txtSearch);

            gridAdmins = gcnew DataGridView();
            gridAdmins->Dock = DockStyle::Fill;
            gridAdmins->ReadOnly = true;
            gridAdmins->AllowUserToAddRows = false;
            gridAdmins->AllowUserToDeleteRows = false;
            gridAdmins->MultiSelect = false;
            gridAdmins->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridAdmins->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridAdmins->BackgroundColor = System::Drawing::SystemColors::Window;
            gridAdmins->Columns->Add(L"id", L"Staff ID");
            gridAdmins->Columns->Add(L"first", L"First Name");
            gridAdmins->Columns->Add(L"last", L"Last Name");
            gridAdmins->Columns->Add(L"position", L"Position");
            gridAdmins->Columns->Add(L"office", L"Office");
            gridAdmins->Columns->Add(L"hired", L"Hire Date");
            gridAdmins->SelectionChanged += gcnew EventHandler(this, &AdminStaffPage::SelectionChanged);
            gridAdmins->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &AdminStaffPage::RowDoubleClicked);

            GroupBox^ details = gcnew GroupBox();
            details->Text = L"Admin Staff Details";
            details->Dock = DockStyle::Bottom;
            details->Height = 150;
            txtDetails = gcnew TextBox();
            txtDetails->Multiline = true;
            txtDetails->ReadOnly = true;
            txtDetails->Dock = DockStyle::Fill;
            details->Controls->Add(txtDetails);

            this->Controls->Add(gridAdmins);   // added first = fills what's left
            this->Controls->Add(details);
            this->Controls->Add(tools);
            this->Load += gcnew EventHandler(this, &AdminStaffPage::PageLoad);
        }

        void LoadAdmins()
        {
            try {
                gridAdmins->Rows->Clear();
                String^ search = txtSearch->Text->Trim()->ToLower();
                for (const AdminStaff& a : AdminStaff::findAll()) {
                    String^ id = toManaged(a.getStaffId());
                    String^ name = toManaged(a.getFullName());
                    if (search->Length > 0 && !id->ToLower()->Contains(search) && !name->ToLower()->Contains(search)) {
                        continue;
                    }
                    gridAdmins->Rows->Add(id, toManaged(a.getFirstName()), toManaged(a.getLastName()),
                        toManaged(a.getPosition()), toManaged(a.getOffice()), toManaged(a.getHireDate()));
                }
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        String^ SelectedId()
        {
            if (gridAdmins->SelectedRows->Count == 0 || gridAdmins->SelectedRows[0]->Cells[0]->Value == nullptr) {
                return L"";
            }
            return gridAdmins->SelectedRows[0]->Cells[0]->Value->ToString();
        }

        void OpenDialog(String^ staffId)
        {
            AdminStaffDialog^ dialog = gcnew AdminStaffDialog();
            dialog->editStaffId = staffId;
            if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                LoadAdmins();
            }
        }

        void PageLoad(Object^, EventArgs^)
        {
            if (this->DesignMode) return;
            LoadAdmins();
        }

        void NewClicked(Object^, EventArgs^) { OpenDialog(L""); }

        void EditClicked(Object^, EventArgs^)
        {
            if (SelectedId()->Length > 0) OpenDialog(SelectedId());
        }

        void RowDoubleClicked(Object^, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex >= 0 && SelectedId()->Length > 0) OpenDialog(SelectedId());
        }

        void RefreshClicked(Object^, EventArgs^) { LoadAdmins(); }

        void SelectionChanged(Object^, EventArgs^)
        {
            try {
                AdminStaff a;
                if (SelectedId()->Length > 0 && AdminStaff::findById(toStd(SelectedId()), a)) {
                    txtDetails->Text = toManaged(a.displayProfile())->Replace("\n", "\r\n");
                }
            }
            catch (const std::exception&) {
                txtDetails->Text = L"";
            }
        }

        void DeleteClicked(Object^, EventArgs^)
        {
            String^ id = SelectedId();
            if (id->Length == 0) return;
            if (MessageBox::Show(L"Delete admin staff member " + id + L"?\n\nTheir login account will also be deleted.",
                    L"Delete Admin Staff", MessageBoxButtons::YesNo, MessageBoxIcon::Warning,
                    MessageBoxDefaultButton::Button2) != System::Windows::Forms::DialogResult::Yes) {
                return;
            }
            try {
                AdminStaff me;
                AdminStaff::findByPersonId(Session::current().getPersonId(), me);
                me.deleteAdminStaff(toStd(id));
                LoadAdmins();
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Delete Admin Staff", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    };
}
