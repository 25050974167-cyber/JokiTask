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
        // Dipakai saat mengambil data dari database.
        // ID lama dipertahankan.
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
        // Dipakai setelah data database selesai dimuat.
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
        // Mengeluarkan TOP dari Stack.
        // =====================================================

        bool pop()
        {
            if (top == nullptr)
            {
                return false;
            }

            Pesanan^ data = top;
            top = data->next;
            data = nullptr;
            jumlah--;

            return true;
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
