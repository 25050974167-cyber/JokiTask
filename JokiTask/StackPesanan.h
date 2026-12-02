
#pragma once

using namespace System;

namespace JokiTask
{
    // =========================================================
    // CLASS PESANAN
    // =========================================================

    public ref class Pesanan
    {
    public:
        int id;
        String^ namaPelanggan;
        String^ namaTugas;
        String^ jenisTugas;
        String^ deadline;
        double harga;
        Pesanan^ next;

        Pesanan(
            int idPesanan,
            String^ pelanggan,
            String^ tugas,
            String^ jenis,
            String^ batasWaktu,
            double hargaJasa
        )
        {
            id = idPesanan;
            namaPelanggan = pelanggan;
            namaTugas = tugas;
            jenisTugas = jenis;
            deadline = batasWaktu;
            harga = hargaJasa;
            next = nullptr;
        }
    };

    // =========================================================
    // CLASS STACK PESANAN
    // Struktur data utama: STACK (LIFO)
    // =========================================================

    public ref class StackPesanan
    {
    private:
        Pesanan^ top;
        int jumlah;
        int nextId;

    public:

        // =====================================================
        // CONSTRUCTOR
        // =====================================================

        StackPesanan()
        {
            top = nullptr;
            jumlah = 0;
            nextId = 1;
        }

        // =====================================================
        // PUSH BARU
        // =====================================================

        void push(
            String^ namaPelanggan,
            String^ namaTugas,
            String^ jenisTugas,
            String^ deadline,
            double harga
        )
        {
            Pesanan^ pesanan = gcnew Pesanan(
                nextId,
                namaPelanggan,
                namaTugas,
                jenisTugas,
                deadline,
                harga
            );

            pesanan->next = top;
            top = pesanan;

            jumlah++;
            nextId++;
        }

        // =====================================================
        // PUSH DENGAN ID
        // Digunakan saat mengambil data dari database.
        // =====================================================

        void pushDenganId(
            int idPesanan,
            String^ namaPelanggan,
            String^ namaTugas,
            String^ jenisTugas,
            String^ deadline,
            double harga
        )
        {
            Pesanan^ pesanan = gcnew Pesanan(
                idPesanan,
                namaPelanggan,
                namaTugas,
                jenisTugas,
                deadline,
                harga
            );

            pesanan->next = top;
            top = pesanan;

            jumlah++;

            if (idPesanan >= nextId)
            {
                nextId = idPesanan + 1;
            }
        }

        // =====================================================
        // PUSH SALINAN
        // Digunakan untuk menyalin pesanan ke riwayat.
        // ID pesanan tetap sama.
        // =====================================================

        void pushSalinan(Pesanan^ sumber)
        {
            if (sumber == nullptr)
            {
                return;
            }

            Pesanan^ salinan = gcnew Pesanan(
                sumber->id,
                sumber->namaPelanggan,
                sumber->namaTugas,
                sumber->jenisTugas,
                sumber->deadline,
                sumber->harga
            );

            salinan->next = top;
            top = salinan;

            jumlah++;
        }

        // =====================================================
        // SET ID BERIKUTNYA
        // =====================================================

        void setNextId(int idBerikutnya)
        {
            if (idBerikutnya > 0)
            {
                nextId = idBerikutnya;
            }
        }

        // =====================================================
        // GET ID BERIKUTNYA
        // =====================================================

        int getNextId()
        {
            return nextId;
        }

        // =====================================================
        // POP
        // Menghapus pesanan paling atas.
        // =====================================================

        bool pop()
        {
            if (top == nullptr)
            {
                return false;
            }

            Pesanan^ data = top;

            top = data->next;
            data->next = nullptr;

            jumlah--;

            return true;
        }

        // =====================================================
        // HAPUS PESANAN BERDASARKAN ID
        // Bisa menghapus TOP, tengah, maupun BOTTOM.
        // =====================================================

        bool hapusDenganId(int idPesanan)
        {
            if (top == nullptr)
            {
                return false;
            }

            // Jika pesanan berada di TOP.
            if (top->id == idPesanan)
            {
                Pesanan^ data = top;

                top = top->next;
                data->next = nullptr;

                jumlah--;

                return true;
            }

            // Cari pesanan di tengah atau bawah.
            Pesanan^ sekarang = top;

            while (sekarang->next != nullptr)
            {
                if (sekarang->next->id == idPesanan)
                {
                    Pesanan^ data = sekarang->next;

                    sekarang->next = data->next;
                    data->next = nullptr;

                    jumlah--;

                    return true;
                }

                sekarang = sekarang->next;
            }

            return false;
        }

        // =====================================================
        // CEK KOSONG
        // =====================================================

        bool isEmpty()
        {
            return top == nullptr;
        }

        // =====================================================
        // GET TOP
        // =====================================================

        Pesanan^ getTop()
        {
            return top;
        }

        // =====================================================
        // GET JUMLAH
        // =====================================================

        int getJumlah()
        {
            return jumlah;
        }
    };
}
