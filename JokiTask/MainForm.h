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


    // =========================================================
    // FORM DAFTAR PESANAN AKTIF
    // =========================================================

    public ref class DaftarPesananForm : public Form
    {
    private:

        StackPesanan^ stack;

        DataGridView^ table;

        Button^ btnSelesaikan;

        Button^ btnHapus;

        Button^ btnTutup;


    public:

        int IdPesananUntukDiselesaikan;

        bool AdaPesananUntukDiselesaikan;

        DaftarPesananForm(StackPesanan^ sumberStack)
        {
            stack = sumberStack;

            IdPesananUntukDiselesaikan = 0;

            AdaPesananUntukDiselesaikan = false;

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
                "Urutan Stack: TOP -> Bawah | Pilih pesanan untuk menghapus";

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
            // MEMUAT DATA STACK
            // =================================================

            MuatUlangTabel();

            this->Controls->Add(table);


            // =================================================
            // TOMBOL SELESAIKAN PESANAN
            // =================================================

            btnSelesaikan =
                gcnew Button();

            btnSelesaikan->Text =
                "SELESAIKAN PESANAN";

            btnSelesaikan->Location =
                Point(320, 475);

            btnSelesaikan->Size =
                Drawing::Size(170, 40);

            btnSelesaikan->BackColor =
                Color::FromArgb(10, 110, 140);

            btnSelesaikan->ForeColor =
                Color::White;

            btnSelesaikan->FlatStyle =
                FlatStyle::Flat;

            btnSelesaikan->FlatAppearance->BorderSize =
                0;

            btnSelesaikan->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9,
                    FontStyle::Bold
                );

            btnSelesaikan->Cursor =
                Cursors::Hand;

            btnSelesaikan->Click +=
                gcnew EventHandler(
                    this,
                    &DaftarPesananForm::SelesaikanPilihan_Click
                );

            this->Controls->Add(btnSelesaikan);


            // =================================================
            // TOMBOL HAPUS
            // =================================================

            btnHapus =
                gcnew Button();

            btnHapus->Text =
                "HAPUS PESANAN";

            btnHapus->Location =
                Point(510, 475);

            btnHapus->Size =
                Drawing::Size(170, 40);

            btnHapus->BackColor =
                Color::FromArgb(220, 53, 69);

            btnHapus->ForeColor =
                Color::White;

            btnHapus->FlatStyle =
                FlatStyle::Flat;

            btnHapus->FlatAppearance->BorderSize =
                0;

            btnHapus->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9,
                    FontStyle::Bold
                );

            btnHapus->Cursor =
                Cursors::Hand;

            btnHapus->Click +=
                gcnew EventHandler(
                    this,
                    &DaftarPesananForm::Hapus_Click
                );

            this->Controls->Add(btnHapus);


            // =================================================
            // TOMBOL TUTUP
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
                Color::FromArgb(20, 184, 166);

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

        // =====================================================
        // MUAT ULANG TABEL
        // =====================================================

        void MuatUlangTabel()
        {
            table->Rows->Clear();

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
                    "Rp " + current->harga.ToString("N0");

                current = current->next;

                posisi++;
            }
        }


        // =====================================================
        // SELESAIKAN PESANAN YANG DIPILIH
        // Mengirim ID pesanan ke MainForm.
        // =====================================================

        void SelesaikanPilihan_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            // Periksa apakah ada baris yang dipilih.
            if (table->SelectedRows->Count == 0)
            {
                MessageBox::Show(
                    "Pilih satu pesanan yang ingin diselesaikan.",
                    "Pilih Pesanan",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning
                );

                return;
            }

            // Ambil ID dari baris yang dipilih.
            Object^ nilaiId =
                table->SelectedRows[0]->Cells["ID"]->Value;

            if (nilaiId == nullptr)
            {
                MessageBox::Show(
                    "ID pesanan tidak valid.",
                    "Kesalahan Data",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Error
                );

                return;
            }

            int idPesanan =
                Convert::ToInt32(nilaiId);

            // Simpan ID agar dapat diproses MainForm.
            IdPesananUntukDiselesaikan = idPesanan;

            AdaPesananUntukDiselesaikan = true;

            // Tutup form dan kembalikan hasil ke MainForm.
            this->DialogResult =
                System::Windows::Forms::DialogResult::OK;

            this->Close();
        }


        // =====================================================
        // HAPUS PESANAN
        // DELETE DATABASE + STACK
        // =====================================================

        void Hapus_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            // -------------------------------------------------
            // 1. PERIKSA PEMILIHAN BARIS
            // -------------------------------------------------

            if (table->SelectedRows->Count == 0)
            {
                MessageBox::Show(
                    "Pilih pesanan yang ingin dihapus terlebih dahulu.",
                    "Pilih Pesanan",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning
                );

                return;
            }


            // -------------------------------------------------
            // 2. AMBIL ID PESANAN
            // -------------------------------------------------

            Object^ nilaiId =
                table->SelectedRows[0]->Cells["ID"]->Value;

            if (nilaiId == nullptr)
            {
                MessageBox::Show(
                    "ID pesanan tidak valid.",
                    "Kesalahan Data",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Error
                );

                return;
            }

            int idPesanan =
                Convert::ToInt32(nilaiId);


            // -------------------------------------------------
            // 3. CARI DATA DI STACK
            // -------------------------------------------------

            Pesanan^ target =
                stack->getTop();

            while (
                target != nullptr &&
                target->id != idPesanan
                )
            {
                target = target->next;
            }

            if (target == nullptr)
            {
                MessageBox::Show(
                    "Pesanan tidak ditemukan di dalam Stack.\n"
                    "Silakan buka kembali daftar pesanan.",
                    "Data Tidak Ditemukan",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning
                );

                MuatUlangTabel();

                return;
            }


            // -------------------------------------------------
            // 4. KONFIRMASI PENGHAPUSAN
            // -------------------------------------------------

            String^ informasi =
                "Apakah Anda yakin ingin menghapus pesanan ini?\n\n"

                "ID         : " + target->id.ToString() + "\n"

                "Pelanggan  : " + target->namaPelanggan + "\n"

                "Tugas      : " + target->namaTugas + "\n"

                "Jenis      : " + target->jenisTugas + "\n"

                "Harga      : Rp " + target->harga.ToString("N0") + "\n\n"

                "Data yang dihapus tidak akan masuk ke riwayat.";

            System::Windows::Forms::DialogResult hasil =
                MessageBox::Show(
                    informasi,
                    "Konfirmasi Hapus Pesanan",
                    MessageBoxButtons::YesNo,
                    MessageBoxIcon::Question
                );

            if (
                hasil !=
                System::Windows::Forms::DialogResult::Yes
                )
            {
                return;
            }


            // -------------------------------------------------
            // 5. HAPUS DARI DATABASE
            // -------------------------------------------------

            bool databaseBerhasil =
                DatabaseManager::HapusPesanan(idPesanan);

            if (!databaseBerhasil)
            {
                MessageBox::Show(
                    "Pesanan gagal dihapus dari database.\n\n"
                    "Data pada Stack tidak diubah.",
                    "Penghapusan Gagal",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Error
                );

                return;
            }


            // -------------------------------------------------
            // 6. HAPUS DARI STACK BERDASARKAN ID
            // -------------------------------------------------

            bool stackBerhasil =
                stack->hapusDenganId(idPesanan);

            if (!stackBerhasil)
            {
                MessageBox::Show(
                    "Data berhasil dihapus dari database, "
                    "tetapi gagal dihapus dari Stack.\n\n"
                    "Silakan tutup dan buka kembali aplikasi "
                    "untuk menyinkronkan data.",
                    "Sinkronisasi Gagal",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Error
                );

                return;
            }


            // -------------------------------------------------
            // 7. REFRESH TABEL
            // -------------------------------------------------

            MuatUlangTabel();


            // -------------------------------------------------
            // 8. NOTIFIKASI BERHASIL
            // -------------------------------------------------

            MessageBox::Show(
                "Pesanan berhasil dihapus.\n\n"
                "ID Pesanan : " + idPesanan.ToString() + "\n\n"
                "Database : Terhapus\n"
                "Stack    : Terhapus\n"
                "Tabel    : Diperbarui",
                "Hapus Berhasil",
                MessageBoxButtons::OK,
                MessageBoxIcon::Information
            );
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
                Color::FromArgb(20, 184, 166);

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
                Color::FromArgb(245, 249, 250);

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
                Color::FromArgb(20, 184, 166);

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
                Color::FromArgb(20, 184, 166);

            btnSimpan->ForeColor =
                Color::White;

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
                    100,
                    116,
                    125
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
                Color::FromArgb(45, 65, 70);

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

        Label^ lblJumlah;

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
                Color::FromArgb(20, 184, 166);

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
                Color::FromArgb(20, 184, 166);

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
                Color::FromArgb(20, 184, 166);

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

        Panel^ dashboardPanel;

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
                    15,
                    118,
                    110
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
                    20,
                    55,
                    65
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
// DASHBOARD PAGE
// =================================================

            dashboardPanel =
                gcnew Panel();

            dashboardPanel->Location =
                Point(0, 0);

            dashboardPanel->Size =
                Drawing::Size(960, 640);

            dashboardPanel->BackColor =
                Color::FromArgb(
                    242,
                    247,
                    249
                );

            dashboardPanel->Visible = true;
            dashboardPanel->Dock = DockStyle::Fill;

            contentPanel->Controls->Add(
                dashboardPanel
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
                Color::FromArgb(20, 184, 166);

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
                Color::FromArgb(20, 184, 166);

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
                Color::FromArgb(20, 184, 166);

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
                    "Pesanan",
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
                Color::FromArgb(20, 184, 166);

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
            // RIWAYAT
            // =================================================

            Button^ btnRiwayat =
                CreateMenuButton(
                    "Riwayat",
                    300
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
                    355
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
            // DASHBOARD HEADING
            // =================================================

            Label^ dashboardTitle =
                gcnew Label();

            dashboardTitle->Text =
                "Ringkasan Dashboard";

            dashboardTitle->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    19,
                    FontStyle::Bold
                );

            dashboardTitle->ForeColor =
                Color::FromArgb(30, 55, 62);

            dashboardTitle->Location =
                Point(22, 18);

            dashboardTitle->AutoSize = true;

            dashboardPanel->Controls->Add(dashboardTitle);


            Label^ dashboardSubtitle =
                gcnew Label();

            dashboardSubtitle->Text =
                "Pantau pesanan dan aktivitas JokiTask";

            dashboardSubtitle->Font =
                gcnew Drawing::Font(
                    "Segoe UI",
                    9
                );

            dashboardSubtitle->ForeColor =
                Color::FromArgb(115, 130, 135);

            dashboardSubtitle->Location =
                Point(24, 49);

            dashboardSubtitle->AutoSize = true;

            dashboardPanel->Controls->Add(dashboardSubtitle);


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
                Point(20, 235);

            topPanel->Size =
                Drawing::Size(
                    880,
                    170
                );

            topPanel->BackColor =
                Color::White;

            topPanel->BorderStyle =
                BorderStyle::FixedSingle;

            dashboardPanel->Controls->Add(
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
                    95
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
                    27,
                    76,
                    83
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
                Point(x, 82);

            card->Size =
                Drawing::Size(
                    200,
                    125
                );

            card->BackColor =
                Color::White;

            card->BorderStyle =
                BorderStyle::FixedSingle;

            dashboardPanel->Controls->Add(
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
                    5,
                    125
                );

            accent->BackColor =
                Color::FromArgb(20, 184, 166);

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
                    title->Contains("PENDAPATAN") ? 17.0f : 23.0f,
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
            // Halaman lain (misalnya Riwayat) dapat mengosongkan
            // contentPanel. Masukkan kembali dashboard sebelum ditampilkan.
            contentPanel->Controls->Clear();

            dashboardPanel->Visible = true;

            if (!contentPanel->Controls->Contains(dashboardPanel))
            {
                contentPanel->Controls->Add(dashboardPanel);
            }

            dashboardPanel->Dock = DockStyle::Fill;
            dashboardPanel->BringToFront();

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


        // =====================================================
        // DAFTAR PESANAN
        // =====================================================


        // =====================================================
        // DAFTAR PESANAN
        // =====================================================

        void Pesanan_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            if (stackPesanan->isEmpty())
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

            form->ShowDialog(this);

            // Jika pengguna memilih Selesaikan Pesanan,
            // proses ID yang dikirim dari DaftarPesananForm.
            if (form->AdaPesananUntukDiselesaikan)
            {
                SelesaikanPesananDenganId(
                    form->IdPesananUntukDiselesaikan
                );
            }

            // Perbarui Dashboard setelah form ditutup.
            RefreshDashboard();
        }



        // =====================================================
        // SELESAIKAN PESANAN BERDASARKAN ID
        // DATABASE + STACK AKTIF + STACK RIWAYAT
        // =====================================================

        void SelesaikanPesananDenganId(int idPesanan)
        {
            // 1. Cari pesanan berdasarkan ID.
            Pesanan^ target =
                stackPesanan->getTop();

            while (
                target != nullptr &&
                target->id != idPesanan
                )
            {
                target = target->next;
            }

            if (target == nullptr)
            {
                MessageBox::Show(
                    "Pesanan tidak ditemukan di Stack aktif.",
                    "Data Tidak Ditemukan",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning
                );

                return;
            }

            // 2. Konfirmasi penyelesaian.
            String^ informasi =
                "Apakah Anda yakin ingin menyelesaikan pesanan ini?\n\n"
                "ID         : " + target->id.ToString() + "\n"
                "Pelanggan  : " + target->namaPelanggan + "\n"
                "Tugas      : " + target->namaTugas + "\n"
                "Jenis      : " + target->jenisTugas + "\n"
                "Harga      : Rp " + target->harga.ToString("N0") + "\n\n"
                "Pesanan akan dipindahkan ke Riwayat.";

            System::Windows::Forms::DialogResult hasil =
                MessageBox::Show(
                    informasi,
                    "Konfirmasi Selesaikan Pesanan",
                    MessageBoxButtons::YesNo,
                    MessageBoxIcon::Question
                );

            if (
                hasil !=
                System::Windows::Forms::DialogResult::Yes
                )
            {
                return;
            }

            // 3. Simpan data sebelum menghapus node.
            double hargaPesanan = target->harga;

            // 4. Perbarui status di database terlebih dahulu.
            bool databaseBerhasil =
                DatabaseManager::TandaiSelesai(idPesanan);

            if (!databaseBerhasil)
            {
                MessageBox::Show(
                    "Pesanan gagal diselesaikan.\n"
                    "Database tidak berhasil diperbarui.\n\n"
                    "Stack tidak diubah.",
                    "Database Error",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Error
                );

                return;
            }

            // 5. Salin pesanan ke Stack riwayat.
            stackRiwayat->pushSalinan(target);

            // 6. Hapus pesanan dari Stack aktif berdasarkan ID.
            bool stackBerhasil =
                stackPesanan->hapusDenganId(idPesanan);

            if (!stackBerhasil)
            {
                MessageBox::Show(
                    "Database berhasil diperbarui, tetapi "
                    "pesanan gagal dihapus dari Stack aktif.\n\n"
                    "Silakan buka kembali aplikasi untuk "
                    "memuat ulang data dari database.",
                    "Sinkronisasi Gagal",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Error
                );

                return;
            }

            // 7. Perbarui statistik.
            jumlahSelesai++;

            totalPendapatan += hargaPesanan;

            // 8. Perbarui Dashboard.
            RefreshDashboard();

            // 9. Notifikasi.
            MessageBox::Show(
                "Pesanan berhasil diselesaikan!\n\n"
                "ID Pesanan : " + idPesanan.ToString() + "\n"
                "Database   : Status Selesai\n"
                "Stack Aktif: Dihapus berdasarkan ID\n"
                "Riwayat    : Pesanan ditambahkan\n"
                "Dashboard  : Diperbarui",
                "Pesanan Berhasil Diselesaikan",
                MessageBoxButtons::OK,
                MessageBoxIcon::Information
            );
        }


        // =====================================================
        // SELESAIKAN PESANAN
        // POP
        // =====================================================

      // GANTI SELURUH fungsi Selesaikan_Click lama di MainForm.h
// dengan fungsi berikut.


        // =====================================================
        // SELESAIKAN PESANAN
        // PILIH PESANAN DARI DAFTAR AKTIF
        // =====================================================

        void Selesaikan_Click(
            Object^ sender,
            EventArgs^ e
        )
        {
            if (stackPesanan->isEmpty())
            {
                MessageBox::Show(
                    "Belum ada pesanan aktif.",
                    "Selesaikan Pesanan",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Information
                );

                return;
            }

            // Tampilkan daftar seluruh pesanan aktif.
            DaftarPesananForm^ form =
                gcnew DaftarPesananForm(
                    stackPesanan
                );

            form->ShowDialog(this);

            // Periksa apakah pengguna memilih pesanan.
            if (form->AdaPesananUntukDiselesaikan)
            {
                SelesaikanPesananDenganId(
                    form->IdPesananUntukDiselesaikan
                );
            }

            // Perbarui dashboard.
            RefreshDashboard();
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

        // Menampilkan Form sebagai halaman di dalam contentPanel.
        void TampilkanHalaman(Form^ halaman)
        {
            // Lepaskan halaman sebelumnya tanpa menghapus objek dashboard.
            contentPanel->Controls->Clear();

            dashboardPanel->Visible = false;

            halaman->TopLevel = false;

            halaman->FormBorderStyle =
                System::Windows::Forms::FormBorderStyle::None;

            halaman->Dock = DockStyle::Fill;

            contentPanel->Controls->Add(halaman);

            halaman->Show();

            halaman->BringToFront();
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
                gcnew RiwayatPesananForm(stackRiwayat);

            TampilkanHalaman(form);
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