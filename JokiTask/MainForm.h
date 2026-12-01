#pragma once

#include "StackPesanan.h"
#include "DatabaseManager.h"

namespace JokiTask
{
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;


    // =========================================================
    // FORM DAFTAR PESANAN AKTIF
    // =========================================================

    public ref class DaftarPesananForm : public Form
    {
    private:

        DataGridView^ table;

        Button^ btnTutup;

        Label^ lblJumlah;


    public:

        DaftarPesananForm(StackPesanan^ stack)
        {
            this->Text =
                "JokiTask - Daftar Pesanan";

            this->ClientSize =
                Drawing::Size(900, 540);

            this->StartPosition =
                FormStartPosition::CenterParent;

            this->BackColor =
                Color::FromArgb(242, 247, 249);

            this->FormBorderStyle =
                System::Windows::Forms::FormBorderStyle::FixedSingle;

            this->MaximizeBox = false;
            this->MinimizeBox = false;


            // =================================================
            // TITLE
            // =================================================

            Label^ title =
                gcnew Label();

            title->Text =
                "DAFTAR PESANAN AKTIF";

            title->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    20,
                    FontStyle::Bold
                );

            title->ForeColor =
                Color::FromArgb(10, 110, 140);

            title->Location =
                Point(30, 25);

            title->AutoSize = true;

            this->Controls->Add(title);


            // =================================================
            // INFO
            // =================================================

            Label^ info =
                gcnew Label();

            info->Text =
                "Urutan Stack: TOP -> Bawah";

            info->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9
                );

            info->ForeColor =
                Color::Gray;

            info->Location =
                Point(32, 65);

            info->AutoSize = true;

            this->Controls->Add(info);


            // =================================================
            // TABLE
            // =================================================

            table =
                gcnew DataGridView();

            table->Location =
                Point(30, 100);

            table->Size =
                Drawing::Size(840, 350);

            table->ReadOnly = true;

            table->AllowUserToAddRows = false;

            table->AllowUserToDeleteRows = false;

            table->RowHeadersVisible = false;

            table->MultiSelect = false;

            table->SelectionMode =
                DataGridViewSelectionMode::FullRowSelect;

            table->AutoSizeColumnsMode =
                DataGridViewAutoSizeColumnsMode::Fill;

            table->BackgroundColor =
                Color::White;

            table->BorderStyle =
                BorderStyle::None;


            // =================================================
            // HEADER TABLE
            // =================================================

            table->ColumnHeadersDefaultCellStyle->BackColor =
                Color::FromArgb(5, 78, 105);

            table->ColumnHeadersDefaultCellStyle->ForeColor =
                Color::White;

            table->ColumnHeadersDefaultCellStyle->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9,
                    FontStyle::Bold
                );


            // =================================================
            // COLUMN
            // =================================================

            table->Columns->Add(
                "Posisi",
                "Posisi"
            );

            table->Columns->Add(
                "ID",
                "ID"
            );

            table->Columns->Add(
                "Pelanggan",
                "Pelanggan"
            );

            table->Columns->Add(
                "Tugas",
                "Tugas"
            );

            table->Columns->Add(
                "Jenis",
                "Jenis"
            );

            table->Columns->Add(
                "Deadline",
                "Deadline"
            );

            table->Columns->Add(
                "Harga",
                "Harga"
            );


            // =================================================
            // MEMBACA STACK
            // =================================================

            Pesanan^ current =
                stack->getTop();

            int posisi = 1;


            while (current != nullptr)
            {
                int row =
                    table->Rows->Add();


                table->Rows[row]->Cells["Posisi"]->Value =
                    posisi.ToString();


                table->Rows[row]->Cells["ID"]->Value =
                    current->id.ToString();


                table->Rows[row]->Cells["Pelanggan"]->Value =
                    current->namaPelanggan;


                table->Rows[row]->Cells["Tugas"]->Value =
                    current->namaTugas;


                table->Rows[row]->Cells["Jenis"]->Value =
                    current->jenisTugas;


                table->Rows[row]->Cells["Deadline"]->Value =
                    current->deadline;


                table->Rows[row]->Cells["Harga"]->Value =
                    "Rp " +
                    current->harga.ToString("N0");


                current =
                    current->next;

                posisi++;
            }


            this->Controls->Add(table);


            // =================================================
            // TUTUP
            // =================================================

            btnTutup =
                gcnew Button();

            btnTutup->Text =
                "TUTUP";

            btnTutup->Location =
                Point(700, 475);

            btnTutup->Size =
                Drawing::Size(170, 40);

            btnTutup->BackColor =
                Color::FromArgb(57, 255, 20);

            btnTutup->ForeColor =
                Color::Black;

            btnTutup->FlatStyle =
                FlatStyle::Flat;

            btnTutup->FlatAppearance->BorderSize =
                0;

            btnTutup->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    10,
                    FontStyle::Bold
                );

            btnTutup->Cursor =
                Cursors::Hand;


            btnTutup->Click +=
                gcnew EventHandler(
                    this,
                    &DaftarPesananForm::Tutup_Click
                );


            this->Controls->Add(btnTutup);
        }


    private:

        void Tutup_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            this->Close();
        }
    };



    // =========================================================
    // FORM RIWAYAT PESANAN
    // =========================================================

    public ref class RiwayatPesananForm : public Form
    {
    private:

        DataGridView^ table;

        Button^ btnTutup;


    public:

        RiwayatPesananForm(StackPesanan^ stack)
        {
            this->Text =
                "JokiTask - Riwayat Pesanan";

            this->ClientSize =
                Drawing::Size(900, 540);

            this->StartPosition =
                FormStartPosition::CenterParent;

            this->BackColor =
                Color::FromArgb(242, 247, 249);

            this->FormBorderStyle =
                System::Windows::Forms::FormBorderStyle::FixedSingle;

            this->MaximizeBox = false;
            this->MinimizeBox = false;


            // =================================================
            // TITLE
            // =================================================

            Label^ title =
                gcnew Label();

            title->Text =
                "RIWAYAT PESANAN SELESAI";

            title->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    20,
                    FontStyle::Bold
                );

            title->ForeColor =
                Color::FromArgb(10, 110, 140);

            title->Location =
                Point(30, 25);

            title->AutoSize = true;

            this->Controls->Add(title);


            // =================================================
            // INFO
            // =================================================

            Label^ info =
                gcnew Label();

            info->Text =
                "Pesanan yang telah dikeluarkan dari Stack melalui POP";

            info->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9
                );

            info->ForeColor =
                Color::Gray;

            info->Location =
                Point(32, 65);

            info->AutoSize = true;

            this->Controls->Add(info);


            // =================================================
            // TABLE
            // =================================================

            table =
                gcnew DataGridView();

            table->Location =
                Point(30, 100);

            table->Size =
                Drawing::Size(840, 350);

            table->ReadOnly = true;

            table->AllowUserToAddRows = false;

            table->AllowUserToDeleteRows = false;

            table->RowHeadersVisible = false;

            table->MultiSelect = false;

            table->SelectionMode =
                DataGridViewSelectionMode::FullRowSelect;

            table->AutoSizeColumnsMode =
                DataGridViewAutoSizeColumnsMode::Fill;

            table->BackgroundColor =
                Color::White;

            table->BorderStyle =
                BorderStyle::None;


            // =================================================
            // HEADER
            // =================================================

            table->ColumnHeadersDefaultCellStyle->BackColor =
                Color::FromArgb(5, 78, 105);

            table->ColumnHeadersDefaultCellStyle->ForeColor =
                Color::White;

            table->ColumnHeadersDefaultCellStyle->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9,
                    FontStyle::Bold
                );


            // =================================================
            // COLUMN
            // =================================================

            table->Columns->Add(
                "Urutan",
                "Urutan"
            );

            table->Columns->Add(
                "ID",
                "ID"
            );

            table->Columns->Add(
                "Pelanggan",
                "Pelanggan"
            );

            table->Columns->Add(
                "Tugas",
                "Tugas"
            );

            table->Columns->Add(
                "Jenis",
                "Jenis"
            );

            table->Columns->Add(
                "Deadline",
                "Deadline"
            );

            table->Columns->Add(
                "Harga",
                "Harga"
            );


            // =================================================
            // DATA RIWAYAT
            // =================================================

            if (
                stack->isEmpty()
                )
            {
                int row =
                    table->Rows->Add();


                table->Rows[row]->Cells["Urutan"]->Value =
                    "-";


                table->Rows[row]->Cells["ID"]->Value =
                    "-";


                table->Rows[row]->Cells["Pelanggan"]->Value =
                    "Belum ada riwayat";


                table->Rows[row]->Cells["Tugas"]->Value =
                    "-";


                table->Rows[row]->Cells["Jenis"]->Value =
                    "-";


                table->Rows[row]->Cells["Deadline"]->Value =
                    "-";


                table->Rows[row]->Cells["Harga"]->Value =
                    "-";
            }
            else
            {
                Pesanan^ current =
                    stack->getTop();

                int urutan = 1;


                while (current != nullptr)
                {
                    int row =
                        table->Rows->Add();


                    table->Rows[row]->Cells["Urutan"]->Value =
                        urutan.ToString();


                    table->Rows[row]->Cells["ID"]->Value =
                        current->id.ToString();


                    table->Rows[row]->Cells["Pelanggan"]->Value =
                        current->namaPelanggan;


                    table->Rows[row]->Cells["Tugas"]->Value =
                        current->namaTugas;


                    table->Rows[row]->Cells["Jenis"]->Value =
                        current->jenisTugas;


                    table->Rows[row]->Cells["Deadline"]->Value =
                        current->deadline;


                    table->Rows[row]->Cells["Harga"]->Value =
                        "Rp " +
                        current->harga.ToString("N0");


                    current =
                        current->next;

                    urutan++;
                }
            }


            this->Controls->Add(table);


            // =================================================
            // TUTUP
            // =================================================

            btnTutup =
                gcnew Button();

            btnTutup->Text =
                "TUTUP";

            btnTutup->Location =
                Point(700, 475);

            btnTutup->Size =
                Drawing::Size(170, 40);

            btnTutup->BackColor =
                Color::FromArgb(57, 255, 20);

            btnTutup->ForeColor =
                Color::Black;

            btnTutup->FlatStyle =
                FlatStyle::Flat;

            btnTutup->FlatAppearance->BorderSize =
                0;

            btnTutup->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    10,
                    FontStyle::Bold
                );

            btnTutup->Cursor =
                Cursors::Hand;


            btnTutup->Click +=
                gcnew EventHandler(
                    this,
                    &RiwayatPesananForm::Tutup_Click
                );


            this->Controls->Add(btnTutup);
        }


    private:

        void Tutup_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            this->Close();
        }
    };



    // =========================================================
    // FORM TAMBAH PESANAN
    // =========================================================

    public ref class AddOrderForm : public Form
    {
    private:

        TextBox^ txtNamaPelanggan;

        TextBox^ txtNamaTugas;

        ComboBox^ cmbJenisTugas;

        DateTimePicker^ dtDeadline;

        NumericUpDown^ numHarga;

        Button^ btnSimpan;

        Button^ btnBatal;


    public:

        String^ NamaPelanggan;

        String^ NamaTugas;

        String^ JenisTugas;

        String^ Deadline;

        double Harga;


        AddOrderForm()
        {
            NamaPelanggan = "";

            NamaTugas = "";

            JenisTugas = "";

            Deadline = "";

            Harga = 0;


            // =================================================
            // FORM
            // =================================================

            this->Text =
                "JokiTask - Tambah Pesanan";

            this->ClientSize =
                Drawing::Size(480, 550);

            this->StartPosition =
                FormStartPosition::CenterParent;

            this->BackColor =
                Color::FromArgb(10, 40, 55);

            this->FormBorderStyle =
                System::Windows::Forms::FormBorderStyle::FixedSingle;

            this->MaximizeBox = false;

            this->MinimizeBox = false;


            // =================================================
            // TITLE
            // =================================================

            Label^ title =
                gcnew Label();

            title->Text =
                "TAMBAH PESANAN";

            title->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    18,
                    FontStyle::Bold
                );

            title->ForeColor =
                Color::FromArgb(
                    57,
                    255,
                    20
                );

            title->Location =
                Point(35, 25);

            title->AutoSize = true;

            this->Controls->Add(title);


            // =================================================
            // PELANGGAN
            // =================================================

            AddLabel(
                "Nama Pelanggan",
                40,
                85
            );


            txtNamaPelanggan =
                gcnew TextBox();

            txtNamaPelanggan->Location =
                Point(40, 115);

            txtNamaPelanggan->Size =
                Drawing::Size(400, 30);

            txtNamaPelanggan->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    10
                );

            this->Controls->Add(
                txtNamaPelanggan
            );


            // =================================================
            // TUGAS
            // =================================================

            AddLabel(
                "Nama Tugas",
                40,
                160
            );


            txtNamaTugas =
                gcnew TextBox();

            txtNamaTugas->Location =
                Point(40, 190);

            txtNamaTugas->Size =
                Drawing::Size(400, 30);

            txtNamaTugas->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    10
                );

            this->Controls->Add(
                txtNamaTugas
            );


            // =================================================
            // JENIS TUGAS
            // =================================================

            AddLabel(
                "Jenis Tugas",
                40,
                235
            );


            cmbJenisTugas =
                gcnew ComboBox();

            cmbJenisTugas->Location =
                Point(40, 265);

            cmbJenisTugas->Size =
                Drawing::Size(400, 30);

            cmbJenisTugas->DropDownStyle =
                ComboBoxStyle::DropDownList;


            cmbJenisTugas->Items->Add(
                "Pemrograman"
            );

            cmbJenisTugas->Items->Add(
                "Desain Grafis"
            );

            cmbJenisTugas->Items->Add(
                "Website"
            );

            cmbJenisTugas->Items->Add(
                "Mobile App"
            );

            cmbJenisTugas->Items->Add(
                "Laporan"
            );

            cmbJenisTugas->Items->Add(
                "Presentasi"
            );

            cmbJenisTugas->Items->Add(
                "Lainnya"
            );


            cmbJenisTugas->SelectedIndex =
                0;

            this->Controls->Add(
                cmbJenisTugas
            );


            // =================================================
            // DEADLINE
            // =================================================

            AddLabel(
                "Deadline",
                40,
                310
            );


            dtDeadline =
                gcnew DateTimePicker();

            dtDeadline->Location =
                Point(40, 340);

            dtDeadline->Size =
                Drawing::Size(400, 30);

            dtDeadline->Format =
                DateTimePickerFormat::Long;

            this->Controls->Add(
                dtDeadline
            );


            // =================================================
            // HARGA
            // =================================================

            AddLabel(
                "Harga Jasa",
                40,
                385
            );


            numHarga =
                gcnew NumericUpDown();

            numHarga->Location =
                Point(40, 415);

            numHarga->Size =
                Drawing::Size(400, 30);

            numHarga->Minimum =
                0;

            numHarga->Maximum =
                100000000;

            numHarga->ThousandsSeparator =
                true;

            this->Controls->Add(
                numHarga
            );


            // =================================================
            // SIMPAN
            // =================================================

            btnSimpan =
                gcnew Button();

            btnSimpan->Text =
                "SIMPAN PESANAN";

            btnSimpan->Location =
                Point(40, 470);

            btnSimpan->Size =
                Drawing::Size(190, 45);

            btnSimpan->BackColor =
                Color::FromArgb(
                    57,
                    255,
                    20
                );

            btnSimpan->ForeColor =
                Color::Black;

            btnSimpan->FlatStyle =
                FlatStyle::Flat;

            btnSimpan->FlatAppearance->BorderSize =
                0;

            btnSimpan->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    10,
                    FontStyle::Bold
                );

            btnSimpan->Cursor =
                Cursors::Hand;


            btnSimpan->Click +=
                gcnew EventHandler(
                    this,
                    &AddOrderForm::Simpan_Click
                );


            this->Controls->Add(
                btnSimpan
            );


            // =================================================
            // BATAL
            // =================================================

            btnBatal =
                gcnew Button();

            btnBatal->Text =
                "BATAL";

            btnBatal->Location =
                Point(250, 470);

            btnBatal->Size =
                Drawing::Size(190, 45);

            btnBatal->BackColor =
                Color::FromArgb(
                    30,
                    70,
                    85
                );

            btnBatal->ForeColor =
                Color::White;

            btnBatal->FlatStyle =
                FlatStyle::Flat;

            btnBatal->FlatAppearance->BorderSize =
                0;

            btnBatal->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    10,
                    FontStyle::Bold
                );

            btnBatal->Cursor =
                Cursors::Hand;


            btnBatal->Click +=
                gcnew EventHandler(
                    this,
                    &AddOrderForm::Batal_Click
                );


            this->Controls->Add(
                btnBatal
            );
        }


    private:

        // =====================================================
        // LABEL
        // =====================================================

        void AddLabel(
            String^ text,
            int x,
            int y
        )
        {
            Label^ label =
                gcnew Label();

            label->Text =
                text;

            label->Location =
                Point(x, y);

            label->AutoSize =
                true;

            label->ForeColor =
                Color::White;

            label->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    10,
                    FontStyle::Bold
                );

            this->Controls->Add(
                label
            );
        }


        // =====================================================
        // SIMPAN
        // =====================================================

        void Simpan_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            if (
                String::IsNullOrWhiteSpace(
                    txtNamaPelanggan->Text
                )
                )
            {
                MessageBox::Show(
                    "Nama pelanggan harus diisi.",
                    "Peringatan",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning
                );

                return;
            }


            if (
                String::IsNullOrWhiteSpace(
                    txtNamaTugas->Text
                )
                )
            {
                MessageBox::Show(
                    "Nama tugas harus diisi.",
                    "Peringatan",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning
                );

                return;
            }


            NamaPelanggan =
                txtNamaPelanggan->Text;

            NamaTugas =
                txtNamaTugas->Text;


            if (
                cmbJenisTugas->SelectedItem !=
                nullptr
                )
            {
                JenisTugas =
                    cmbJenisTugas->
                    SelectedItem->
                    ToString();
            }
            else
            {
                JenisTugas =
                    "Lainnya";
            }


            Deadline =
                dtDeadline->Value.ToString(
                    "dd/MM/yyyy"
                );


            Harga =
                Convert::ToDouble(
                    numHarga->Value
                );


            this->DialogResult =
                System::Windows::Forms::
                DialogResult::OK;


            this->Close();
        }


        // =====================================================
        // BATAL
        // =====================================================

        void Batal_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            this->DialogResult =
                System::Windows::Forms::
                DialogResult::Cancel;

            this->Close();
        }
    };



    // =========================================================
    // FORM VISUALISASI STACK
    // =========================================================

    public ref class StackVisualForm : public Form
    {
    private:

        StackPesanan^ stack;

        Panel^ stackPanel;

        Button^ btnRefresh;

        Button^ btnTutup;


    public:

        StackVisualForm(StackPesanan^ sumberStack)
        {
            stack = sumberStack;

            this->Text =
                "JokiTask - Visualisasi Stack";

            this->ClientSize =
                Drawing::Size(760, 620);

            this->StartPosition =
                FormStartPosition::CenterParent;

            this->BackColor =
                Color::FromArgb(242, 247, 249);

            this->FormBorderStyle =
                System::Windows::Forms::FormBorderStyle::FixedSingle;

            this->MaximizeBox = false;
            this->MinimizeBox = false;


            // =================================================
            // TITLE
            // =================================================

            Label^ title =
                gcnew Label();

            title->Text =
                "VISUALISASI STACK";

            title->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    20,
                    FontStyle::Bold
                );

            title->ForeColor =
                Color::FromArgb(10, 110, 140);

            title->Location =
                Point(30, 25);

            title->AutoSize = true;

            this->Controls->Add(title);


            // =================================================
            // INFO
            // =================================================

            Label^ info =
                gcnew Label();

            info->Text =
                "Stack menggunakan prinsip LIFO (Last In, First Out) - data paling baru berada di TOP.";

            info->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9
                );

            info->ForeColor =
                Color::Gray;

            info->Location =
                Point(32, 65);

            info->AutoSize = true;

            this->Controls->Add(info);


            // =================================================
            // JUMLAH PESANAN AKTIF
            // =================================================

            lblJumlah =
                gcnew Label();

            lblJumlah->Text =
                "Jumlah: 0 pesanan";

            lblJumlah->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9,
                    FontStyle::Bold
                );

            lblJumlah->ForeColor =
                Color::FromArgb(
                    10,
                    110,
                    140
                );

            lblJumlah->TextAlign =
                ContentAlignment::MiddleRight;

            lblJumlah->Location =
                Point(535, 62);

            lblJumlah->Size =
                Drawing::Size(195, 25);

            this->Controls->Add(lblJumlah);


            // =================================================
            // STACK AREA
            // =================================================

            stackPanel =
                gcnew Panel();

            stackPanel->Location =
                Point(30, 100);

            stackPanel->Size =
                Drawing::Size(700, 410);

            stackPanel->BackColor =
                Color::White;

            stackPanel->BorderStyle =
                BorderStyle::FixedSingle;

            // Area Stack dapat di-scroll jika jumlah pesanan banyak
            stackPanel->AutoScroll = true;
            stackPanel->HorizontalScroll->Enabled = false;
            stackPanel->HorizontalScroll->Visible = false;

            this->Controls->Add(stackPanel);


            // =================================================
            // REFRESH
            // =================================================

            btnRefresh =
                gcnew Button();

            btnRefresh->Text =
                "REFRESH";

            btnRefresh->Location =
                Point(390, 545);

            btnRefresh->Size =
                Drawing::Size(160, 40);

            btnRefresh->BackColor =
                Color::FromArgb(
                    10,
                    110,
                    140
                );

            btnRefresh->ForeColor =
                Color::White;

            btnRefresh->FlatStyle =
                FlatStyle::Flat;

            btnRefresh->FlatAppearance->BorderSize =
                0;

            btnRefresh->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9,
                    FontStyle::Bold
                );

            btnRefresh->Cursor =
                Cursors::Hand;

            btnRefresh->Click +=
                gcnew EventHandler(
                    this,
                    &StackVisualForm::Refresh_Click
                );

            this->Controls->Add(btnRefresh);


            // =================================================
            // TUTUP
            // =================================================

            btnTutup =
                gcnew Button();

            btnTutup->Text =
                "TUTUP";

            btnTutup->Location =
                Point(570, 545);

            btnTutup->Size =
                Drawing::Size(160, 40);

            btnTutup->BackColor =
                Color::FromArgb(
                    57,
                    255,
                    20
                );

            btnTutup->ForeColor =
                Color::Black;

            btnTutup->FlatStyle =
                FlatStyle::Flat;

            btnTutup->FlatAppearance->BorderSize =
                0;

            btnTutup->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9,
                    FontStyle::Bold
                );

            btnTutup->Cursor =
                Cursors::Hand;

            btnTutup->Click +=
                gcnew EventHandler(
                    this,
                    &StackVisualForm::Tutup_Click
                );

            this->Controls->Add(btnTutup);


            RefreshStack();
        }


    private:

        // =====================================================
        // REFRESH STACK
        // =====================================================

        void RefreshStack()
        {
            stackPanel->Controls->Clear();

            // Perbarui jumlah data aktif pada Stack.
            int jumlahStack =
                stack->getJumlah();

            lblJumlah->Text =
                "Jumlah: " +
                jumlahStack.ToString() +
                " pesanan";


            // -------------------------------------------------
            // LABEL TOP
            // -------------------------------------------------

            Label^ topLabel =
                gcnew Label();

            topLabel->Text =
                "TOP  →  PUSH / POP";

            topLabel->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    12,
                    FontStyle::Bold
                );

            topLabel->ForeColor =
                Color::FromArgb(
                    57,
                    255,
                    20
                );

            topLabel->Location =
                Point(25, 18);

            topLabel->AutoSize =
                true;

            stackPanel->Controls->Add(topLabel);


            // -------------------------------------------------
            // GARIS TOP
            // -------------------------------------------------

            Panel^ topLine =
                gcnew Panel();

            topLine->Location =
                Point(75, 25);

            topLine->Size =
                Drawing::Size(
                    590,
                    3
                );

            topLine->BackColor =
                Color::FromArgb(
                    57,
                    255,
                    20
                );

            stackPanel->Controls->Add(topLine);


            // -------------------------------------------------
            // STACK KOSONG
            // -------------------------------------------------

            if (stack->isEmpty())
            {
                Label^ emptyLabel =
                    gcnew Label();

                emptyLabel->Text =
                    "STACK KOSONG\n\n"
                    "Belum ada pesanan aktif.";

                emptyLabel->Font =
                    gcnew Drawing::Font(
                        "Segoe UI",
                        14,
                        FontStyle::Bold
                    );

                emptyLabel->ForeColor =
                    Color::Gray;

                emptyLabel->TextAlign =
                    ContentAlignment::MiddleCenter;

                emptyLabel->Location =
                    Point(200, 145);

                emptyLabel->Size =
                    Drawing::Size(
                        300,
                        100
                    );

                stackPanel->Controls->Add(
                    emptyLabel
                );

                return;
            }


            // -------------------------------------------------
            // BACA STACK DARI TOP
            // -------------------------------------------------

            Pesanan^ current =
                stack->getTop();

            int posisi =
                1;

            int y =
                55;


            while (
                current != nullptr
                )
            {
                Panel^ node =
                    gcnew Panel();

                node->Location =
                    Point(85, y);

                node->Size =
                    Drawing::Size(
                        530,
                        65
                    );

                node->BackColor =
                    posisi == 1
                    ?
                    Color::FromArgb(
                        225,
                        255,
                        220
                    )
                    :
                    Color::FromArgb(
                        235,
                        247,
                        250
                    );

                node->BorderStyle =
                    BorderStyle::FixedSingle;


                // -------------------------------------------------
                // POSISI
                // -------------------------------------------------

                Label^ posisiLabel =
                    gcnew Label();

                posisiLabel->Text =
                    posisi == 1
                    ? "TOP"
                    : "POSISI " + posisi.ToString();

                posisiLabel->Font =
                    gcnew Drawing::Font(
                        "Segoe UI",
                        8,
                        FontStyle::Bold
                    );

                posisiLabel->ForeColor =
                    posisi == 1
                    ?
                    Color::FromArgb(
                        20,
                        130,
                        20
                    )
                    :
                    Color::Gray;

                posisiLabel->Location =
                    Point(12, 8);

                posisiLabel->AutoSize =
                    true;

                node->Controls->Add(
                    posisiLabel
                );


                // -------------------------------------------------
                // PENANDA LIFO PADA TOP
                // -------------------------------------------------

                if (posisi == 1)
                {
                    Label^ lifoLabel =
                        gcnew Label();

                    lifoLabel->Text =
                        "← data keluar lebih dulu (POP)";

                    lifoLabel->Font =
                        gcnew Drawing::Font(
                            "Segoe UI",
                            7
                        );

                    lifoLabel->ForeColor =
                        Color::FromArgb(
                            20,
                            130,
                            20
                        );

                    lifoLabel->Location =
                        Point(315, 8);

                    lifoLabel->AutoSize =
                        true;

                    node->Controls->Add(
                        lifoLabel
                    );
                }


                // -------------------------------------------------
                // ID
                // -------------------------------------------------

                Label^ idLabel =
                    gcnew Label();

                idLabel->Text =
                    "ID " +
                    current->id.ToString();

                idLabel->Font =
                    gcnew Drawing::Font(
                        "Segoe UI",
                        9,
                        FontStyle::Bold
                    );

                idLabel->ForeColor =
                    Color::FromArgb(
                        10,
                        110,
                        140
                    );

                idLabel->Location =
                    Point(80, 8);

                idLabel->AutoSize =
                    true;

                node->Controls->Add(
                    idLabel
                );


                // -------------------------------------------------
                // DATA
                // -------------------------------------------------

                Label^ dataLabel =
                    gcnew Label();

                dataLabel->Text =
                    current->namaPelanggan +
                    "  |  " +
                    current->namaTugas +
                    "  |  " +
                    current->jenisTugas;

                dataLabel->Font =
                    gcnew Drawing::Font(
                        "Segoe UI",
                        9
                    );

                dataLabel->ForeColor =
                    Color::FromArgb(
                        40,
                        50,
                        55
                    );

                dataLabel->Location =
                    Point(80, 32);

                dataLabel->AutoSize =
                    true;

                node->Controls->Add(
                    dataLabel
                );


                stackPanel->Controls->Add(
                    node
                );

                // Tanda hubungan antar-node Stack.
                if (current->next != nullptr)
                {
                    Label^ arrow =
                        gcnew Label();

                    arrow->Text =
                        "↓";

                    arrow->Font =
                        gcnew Drawing::Font(
                            "Segoe UI",
                            10,
                            FontStyle::Bold
                        );

                    arrow->ForeColor =
                        Color::Gray;

                    arrow->TextAlign =
                        ContentAlignment::MiddleCenter;

                    arrow->Location =
                        Point(335, y + 64);

                    arrow->Size =
                        Drawing::Size(30, 15);

                    stackPanel->Controls->Add(
                        arrow
                    );
                }


                current =
                    current->next;

                posisi++;

                y += 75;
            }


            // -------------------------------------------------
            // PANAH BAWAH
            // -------------------------------------------------

            Label^ bottomLabel =
                gcnew Label();

            bottomLabel->Text =
                "↓  BOTTOM";

            bottomLabel->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9,
                    FontStyle::Bold
                );

            bottomLabel->ForeColor =
                Color::Gray;

            bottomLabel->Location =
                Point(320, y + 5);

            bottomLabel->AutoSize =
                true;

            stackPanel->Controls->Add(
                bottomLabel
            );

            // Pastikan seluruh isi Stack dapat digulir sampai BOTTOM.
            stackPanel->AutoScrollMinSize =
                Drawing::Size(0, y + 45);
        }


        // =====================================================
        // REFRESH BUTTON
        // =====================================================

        void Refresh_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            RefreshStack();
        }


        // =====================================================
        // TUTUP
        // =====================================================

        void Tutup_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            this->Close();
        }
    };


    // =========================================================
    // MAIN FORM
    // =========================================================

    public ref class MainForm : public Form
    {
    private:

        StackPesanan^ stackPesanan;

        StackPesanan^ stackRiwayat;

        Panel^ sidebar;

        Panel^ header;

        Panel^ contentPanel;

        Label^ lblTotal;

        Label^ lblAktif;

        Label^ lblSelesai;

        Label^ lblPendapatan;

        Label^ lblTopInfo;

        int jumlahSelesai;

        double totalPendapatan;


    public:

        MainForm()
        {
            stackPesanan =
                gcnew StackPesanan();

            stackRiwayat =
                gcnew StackPesanan();

            jumlahSelesai =
                0;

            totalPendapatan =
                0;

            DatabaseManager::InitializeDatabase();

            DatabaseManager::LoadAktif(
                stackPesanan
            );

            DatabaseManager::LoadRiwayat(
                stackRiwayat
            );

            jumlahSelesai =
                DatabaseManager::GetJumlahSelesai();

            totalPendapatan =
                DatabaseManager::GetTotalPendapatan();

            InitializeComponent();

            RefreshDashboard();
        }


    private:

        // =====================================================
        // INITIALIZE
        // =====================================================

        void InitializeComponent()
        {
            this->Text =
                "JokiTask - Sistem Manajemen Pesanan";

            this->ClientSize =
                Drawing::Size(
                    1200,
                    720
                );

            this->StartPosition =
                FormStartPosition::CenterScreen;

            this->BackColor =
                Color::FromArgb(
                    242,
                    247,
                    249
                );

            this->FormBorderStyle =
                System::Windows::Forms::
                FormBorderStyle::FixedSingle;

            this->MaximizeBox =
                false;

            this->MinimizeBox =
                false;


            // =================================================
            // HEADER
            // =================================================

            header =
                gcnew Panel();

            header->Location =
                Point(0, 0);

            header->Size =
                Drawing::Size(
                    1200,
                    80
                );

            header->BackColor =
                Color::FromArgb(
                    10,
                    110,
                    140
                );

            this->Controls->Add(
                header
            );


            // =================================================
            // SIDEBAR
            // =================================================

            sidebar =
                gcnew Panel();

            sidebar->Location =
                Point(0, 80);

            sidebar->Size =
                Drawing::Size(
                    240,
                    640
                );

            sidebar->BackColor =
                Color::FromArgb(
                    5,
                    78,
                    105
                );

            this->Controls->Add(
                sidebar
            );


            // =================================================
            // CONTENT
            // =================================================

            contentPanel =
                gcnew Panel();

            contentPanel->Location =
                Point(240, 80);

            contentPanel->Size =
                Drawing::Size(
                    960,
                    640
                );

            contentPanel->BackColor =
                Color::FromArgb(
                    242,
                    247,
                    249
                );

            this->Controls->Add(
                contentPanel
            );


            // =================================================
            // HEADER TITLE
            // =================================================

            Label^ headerTitle =
                gcnew Label();

            headerTitle->Text =
                "JokiTask";

            headerTitle->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    24,
                    FontStyle::Bold
                );

            headerTitle->ForeColor =
                Color::White;

            headerTitle->Location =
                Point(50, 20);

            headerTitle->AutoSize =
                true;

            header->Controls->Add(
                headerTitle
            );


            // =================================================
            // ONLINE
            // =================================================

            Label^ online =
                gcnew Label();

            online->Text =
                "● ONLINE";

            online->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    11,
                    FontStyle::Bold
                );

            online->ForeColor =
                Color::FromArgb(
                    57,
                    255,
                    20
                );

            online->Location =
                Point(1000, 25);

            online->AutoSize =
                true;

            header->Controls->Add(
                online
            );


            // =================================================
            // LOGO
            // =================================================

            Label^ logo =
                gcnew Label();

            logo->Text =
                "JOKITASK";

            logo->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    24,
                    FontStyle::Bold
                );

            logo->ForeColor =
                Color::FromArgb(
                    57,
                    255,
                    20
                );

            logo->Location =
                Point(40, 35);

            logo->AutoSize =
                true;

            sidebar->Controls->Add(
                logo
            );


            // =================================================
            // SUB LOGO
            // =================================================

            Label^ subLogo =
                gcnew Label();

            subLogo->Text =
                "Task Management";

            subLogo->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    10
                );

            subLogo->ForeColor =
                Color::White;

            subLogo->Location =
                Point(42, 75);

            subLogo->AutoSize =
                true;

            sidebar->Controls->Add(
                subLogo
            );


            // =================================================
            // GARIS
            // =================================================

            Panel^ garis =
                gcnew Panel();

            garis->Location =
                Point(40, 105);

            garis->Size =
                Drawing::Size(
                    190,
                    4
                );

            garis->BackColor =
                Color::FromArgb(
                    57,
                    255,
                    20
                );

            sidebar->Controls->Add(
                garis
            );


            // =================================================
            // DASHBOARD
            // =================================================

            Button^ btnDashboard =
                CreateMenuButton(
                    "Dashboard",
                    135
                );

            btnDashboard->Click +=
                gcnew EventHandler(
                    this,
                    &MainForm::Dashboard_Click
                );

            sidebar->Controls->Add(
                btnDashboard
            );


            // =================================================
            // DAFTAR PESANAN
            // =================================================

            Button^ btnPesanan =
                CreateMenuButton(
                    "Daftar Pesanan",
                    190
                );

            btnPesanan->Click +=
                gcnew EventHandler(
                    this,
                    &MainForm::Pesanan_Click
                );

            sidebar->Controls->Add(
                btnPesanan
            );


            // =================================================
            // TAMBAH
            // =================================================

            Button^ btnTambah =
                CreateMenuButton(
                    "+  Tambah Pesanan",
                    245
                );

            btnTambah->BackColor =
                Color::FromArgb(
                    57,
                    255,
                    20
                );

            btnTambah->ForeColor =
                Color::Black;

            btnTambah->Click +=
                gcnew EventHandler(
                    this,
                    &MainForm::Tambah_Click
                );

            sidebar->Controls->Add(
                btnTambah
            );


            // =================================================
            // SELESAIKAN
            // =================================================

            Button^ btnSelesai =
                CreateMenuButton(
                    "Selesaikan Pesanan",
                    300
                );

            btnSelesai->Click +=
                gcnew EventHandler(
                    this,
                    &MainForm::Selesaikan_Click
                );

            sidebar->Controls->Add(
                btnSelesai
            );


            // =================================================
            // RIWAYAT
            // =================================================

            Button^ btnRiwayat =
                CreateMenuButton(
                    "Riwayat Pesanan",
                    355
                );

            btnRiwayat->Click +=
                gcnew EventHandler(
                    this,
                    &MainForm::Riwayat_Click
                );

            sidebar->Controls->Add(
                btnRiwayat
            );


            // =================================================
            // VISUALISASI STACK
            // =================================================

            Button^ btnVisualStack =
                CreateMenuButton(
                    "Visualisasi Stack",
                    410
                );

            btnVisualStack->Click +=
                gcnew EventHandler(
                    this,
                    &MainForm::VisualStack_Click
                );

            sidebar->Controls->Add(
                btnVisualStack
            );


            // =================================================
            // KELUAR
            // =================================================

            Button^ btnKeluar =
                CreateMenuButton(
                    "Keluar",
                    570
                );

            btnKeluar->Click +=
                gcnew EventHandler(
                    this,
                    &MainForm::Keluar_Click
                );

            sidebar->Controls->Add(
                btnKeluar
            );


            // =================================================
            // CARD 1
            // =================================================

            lblTotal =
                CreateCard(
                    "TOTAL PESANAN",
                    20
                );


            // =================================================
            // CARD 2
            // =================================================

            lblAktif =
                CreateCard(
                    "PESANAN AKTIF",
                    240
                );


            // =================================================
            // CARD 3
            // =================================================

            lblSelesai =
                CreateCard(
                    "PESANAN SELESAI",
                    460
                );


            // =================================================
            // CARD 4
            // =================================================

            lblPendapatan =
                CreateCard(
                    "TOTAL PENDAPATAN",
                    680
                );


            // =================================================
            // TOP PANEL
            // =================================================

            Panel^ topPanel =
                gcnew Panel();

            topPanel->Location =
                Point(20, 180);

            topPanel->Size =
                Drawing::Size(
                    880,
                    150
                );

            topPanel->BackColor =
                Color::White;

            contentPanel->Controls->Add(
                topPanel
            );


            // =================================================
            // TOP TITLE
            // =================================================

            Label^ topTitle =
                gcnew Label();

            topTitle->Text =
                "TOP PESANAN";

            topTitle->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    13,
                    FontStyle::Bold
                );

            topTitle->ForeColor =
                Color::FromArgb(
                    10,
                    110,
                    140
                );

            topTitle->Location =
                Point(20, 15);

            topTitle->AutoSize =
                true;

            topPanel->Controls->Add(
                topTitle
            );


            // =================================================
            // TOP INFO
            // =================================================

            lblTopInfo =
                gcnew Label();

            lblTopInfo->Location =
                Point(20, 55);

            lblTopInfo->Size =
                Drawing::Size(
                    820,
                    80
                );

            lblTopInfo->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    10
                );

            lblTopInfo->ForeColor =
                Color::Gray;

            topPanel->Controls->Add(
                lblTopInfo
            );
        }


        // =====================================================
        // CREATE MENU BUTTON
        // =====================================================

        Button^ CreateMenuButton(
            String^ text,
            int y
        )
        {
            Button^ button =
                gcnew Button();

            button->Text =
                text;

            button->Location =
                Point(25, y);

            button->Size =
                Drawing::Size(
                    200,
                    45
                );

            button->BackColor =
                Color::FromArgb(
                    8,
                    90,
                    118
                );

            button->ForeColor =
                Color::White;

            button->FlatStyle =
                FlatStyle::Flat;

            button->FlatAppearance->BorderSize =
                0;

            button->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    10,
                    FontStyle::Bold
                );

            button->Cursor =
                Cursors::Hand;

            return button;
        }


        // =====================================================
        // CREATE CARD
        // =====================================================

        Label^ CreateCard(
            String^ title,
            int x
        )
        {
            Panel^ card =
                gcnew Panel();

            card->Location =
                Point(x, 25);

            card->Size =
                Drawing::Size(
                    200,
                    120
                );

            card->BackColor =
                Color::White;

            contentPanel->Controls->Add(
                card
            );


            // -------------------------------------------------
            // ACCENT
            // -------------------------------------------------

            Panel^ accent =
                gcnew Panel();

            accent->Location =
                Point(0, 0);

            accent->Size =
                Drawing::Size(
                    6,
                    120
                );

            accent->BackColor =
                Color::FromArgb(
                    57,
                    255,
                    20
                );

            card->Controls->Add(
                accent
            );


            // -------------------------------------------------
            // TITLE
            // -------------------------------------------------

            Label^ titleLabel =
                gcnew Label();

            titleLabel->Text =
                title;

            titleLabel->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    8,
                    FontStyle::Bold
                );

            titleLabel->ForeColor =
                Color::Gray;

            titleLabel->Location =
                Point(18, 18);

            titleLabel->AutoSize =
                true;

            card->Controls->Add(
                titleLabel
            );


            // -------------------------------------------------
            // VALUE
            // -------------------------------------------------

            Label^ valueLabel =
                gcnew Label();

            valueLabel->Text =
                "0";

            valueLabel->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    23,
                    FontStyle::Bold
                );

            valueLabel->ForeColor =
                Color::FromArgb(
                    10,
                    110,
                    140
                );

            valueLabel->Location =
                Point(18, 50);

            valueLabel->AutoSize =
                true;

            card->Controls->Add(
                valueLabel
            );


            return valueLabel;
        }


        // =====================================================
        // REFRESH DASHBOARD
        // =====================================================

        void RefreshDashboard()
        {
            int jumlahAktif =
                stackPesanan->getJumlah();


            // -------------------------------------------------
            // TOTAL
            // -------------------------------------------------

            lblTotal->Text =
                (
                    jumlahAktif +
                    jumlahSelesai
                    ).ToString();


            // -------------------------------------------------
            // AKTIF
            // -------------------------------------------------

            lblAktif->Text =
                jumlahAktif.ToString();


            // -------------------------------------------------
            // SELESAI
            // -------------------------------------------------

            lblSelesai->Text =
                jumlahSelesai.ToString();


            // -------------------------------------------------
            // PENDAPATAN
            // -------------------------------------------------

            lblPendapatan->Text =
                "Rp " +
                totalPendapatan.ToString("N0");


            // -------------------------------------------------
            // STACK KOSONG
            // -------------------------------------------------

            if (
                stackPesanan->isEmpty()
                )
            {
                lblTopInfo->Text =
                    "Belum ada pesanan aktif.\n\n"
                    "Klik '+ Tambah Pesanan' "
                    "untuk menambahkan pesanan.";

                return;
            }


            // -------------------------------------------------
            // TOP
            // -------------------------------------------------

            Pesanan^ topPesanan =
                stackPesanan->getTop();


            lblTopInfo->Text =
                "ID         : " +
                topPesanan->id.ToString() +
                "\n" +

                "Pelanggan  : " +
                topPesanan->namaPelanggan +
                "\n" +

                "Tugas      : " +
                topPesanan->namaTugas +
                " (" +
                topPesanan->jenisTugas +
                ")";
        }


        // =====================================================
        // DASHBOARD
        // =====================================================

        void Dashboard_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            RefreshDashboard();
        }


        // =====================================================
        // TAMBAH PESANAN
        // PUSH
        // =====================================================

        void Tambah_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            AddOrderForm^ form =
                gcnew AddOrderForm();


            System::Windows::Forms::DialogResult hasil =
                form->ShowDialog(
                    this
                );


            if (
                hasil ==
                System::Windows::Forms::
                DialogResult::OK
                )
            {
                stackPesanan->push(
                    form->NamaPelanggan,
                    form->NamaTugas,
                    form->JenisTugas,
                    form->Deadline,
                    form->Harga
                );


                Pesanan^ pesananBaru =
                    stackPesanan->getTop();


                bool tersimpan =
                    DatabaseManager::SimpanPesanan(
                        pesananBaru
                    );


                if (!tersimpan)
                {
                    // Rollback jika penyimpanan database gagal.
                    stackPesanan->pop();
                    RefreshDashboard();
                    return;
                }


                RefreshDashboard();


                MessageBox::Show(
                    "Pesanan berhasil ditambahkan!\n\n"
                    "Operasi : PUSH\n"
                    "Pesanan masuk ke posisi TOP Stack.",
                    "PUSH Berhasil",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Information
                );
            }
        }


        // =====================================================
        // DAFTAR PESANAN
        // =====================================================

        void Pesanan_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            if (
                stackPesanan->isEmpty()
                )
            {
                MessageBox::Show(
                    "Belum ada pesanan aktif.",
                    "Daftar Pesanan",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Information
                );

                return;
            }


            DaftarPesananForm^ form =
                gcnew DaftarPesananForm(
                    stackPesanan
                );


            form->ShowDialog(
                this
            );
        }


        // =====================================================
        // SELESAIKAN PESANAN
        // POP
        // =====================================================

        void Selesaikan_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            if (
                stackPesanan->isEmpty()
                )
            {
                MessageBox::Show(
                    "Tidak ada pesanan aktif.\n\n"
                    "Stack sedang kosong.",
                    "Stack Kosong",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning
                );

                return;
            }


            // -------------------------------------------------
            // AMBIL TOP
            // -------------------------------------------------

            Pesanan^ topPesanan =
                stackPesanan->getTop();


            // -------------------------------------------------
            // INFORMASI
            // -------------------------------------------------

            String^ informasi =
                "Pesanan TOP akan diselesaikan.\n\n"

                "ID          : " +
                topPesanan->id.ToString() +

                "\n"

                "Pelanggan   : " +
                topPesanan->namaPelanggan +

                "\n"

                "Tugas       : " +
                topPesanan->namaTugas +

                "\n"

                "Jenis       : " +
                topPesanan->jenisTugas +

                "\n"

                "Harga       : Rp " +
                topPesanan->harga.ToString("N0") +

                "\n\n"

                "Operasi     : POP";


            // -------------------------------------------------
            // KONFIRMASI
            // -------------------------------------------------

            System::Windows::Forms::DialogResult hasil =
                MessageBox::Show(
                    informasi,
                    "Konfirmasi POP",
                    MessageBoxButtons::YesNo,
                    MessageBoxIcon::Question
                );


            if (
                hasil !=
                System::Windows::Forms::
                DialogResult::Yes
                )
            {
                return;
            }


            // -------------------------------------------------
            // UPDATE DATABASE TERLEBIH DAHULU
            // -------------------------------------------------

            bool databaseBerhasil =
                DatabaseManager::TandaiSelesai(
                    topPesanan->id
                );


            if (!databaseBerhasil)
            {
                MessageBox::Show(
                    "Pesanan tidak dapat diselesaikan karena "
                    "database gagal diperbarui.",
                    "Database Error",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Error
                );

                return;
            }


            // -------------------------------------------------
            // SALIN KE RIWAYAT
            // -------------------------------------------------

            stackRiwayat->pushSalinan(
                topPesanan
            );


            // -------------------------------------------------
            // POP
            // -------------------------------------------------

            bool berhasil =
                stackPesanan->pop();


            // -------------------------------------------------
            // HASIL
            // -------------------------------------------------

            if (
                berhasil
                )
            {
                // Pendapatan hanya ditambahkan jika POP berhasil.
                totalPendapatan +=
                    topPesanan->harga;

                jumlahSelesai++;

                RefreshDashboard();


                MessageBox::Show(
                    "Pesanan berhasil diselesaikan.\n\n"
                    "Operasi : POP\n"
                    "Pesanan telah dipindahkan ke Riwayat.",
                    "POP Berhasil",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Information
                );
            }
        }


        // =====================================================
        // VISUALISASI STACK
        // =====================================================

        void VisualStack_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            StackVisualForm^ form =
                gcnew StackVisualForm(
                    stackPesanan
                );

            form->ShowDialog(
                this
            );
        }


        // =====================================================
        // RIWAYAT
        // =====================================================

        void Riwayat_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            RiwayatPesananForm^ form =
                gcnew RiwayatPesananForm(
                    stackRiwayat
                );


            form->ShowDialog(
                this
            );
        }


        // =====================================================
        // KELUAR
        // =====================================================

        void Keluar_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            System::Windows::Forms::DialogResult hasil =
                MessageBox::Show(
                    "Apakah Anda yakin ingin keluar?",
                    "Konfirmasi Keluar",
                    MessageBoxButtons::YesNo,
                    MessageBoxIcon::Question
                );


            if (
                hasil ==
                System::Windows::Forms::
                DialogResult::Yes
                )
            {
                Application::Exit();
            }
        }
    };
}