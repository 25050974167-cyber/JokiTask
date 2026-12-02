#pragma once

#include "StackPesanan.h"
#include "sqlite3.h"

#include <string>
#include <vcclr.h>

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace System::Runtime::InteropServices;
using namespace System::Windows::Forms;

namespace JokiTask
{
    // =========================================================
    // DATABASE MANAGER
    // SQLite native - tanpa System.Data.SQLite / NuGet
    // =========================================================

    public ref class DatabaseManager abstract sealed
    {
    private:

        // =====================================================
        // PATH DATABASE
        // =====================================================

        static String^ GetDatabasePath()
        {
            return Path::Combine(
                Application::StartupPath,
                "JokiTask.db"
            );
        }

        // =====================================================
        // KONVERSI String^ -> std::string UTF-8
        // =====================================================

        static std::string ToUtf8(String^ value)
        {
            if (value == nullptr)
            {
                return std::string();
            }

            array<Byte>^ bytes =
                Encoding::UTF8->GetBytes(value);

            if (bytes->Length == 0)
            {
                return std::string();
            }

            pin_ptr<Byte> pinned = &bytes[0];

            return std::string(
                reinterpret_cast<char*>(pinned),
                bytes->Length
            );
        }

        // =====================================================
        // KONVERSI UTF-8 SQLITE -> String^
        // =====================================================

        static String^ FromUtf8(
            const unsigned char* text,
            int length
        )
        {
            if (text == nullptr || length <= 0)
            {
                return String::Empty;
            }

            array<Byte>^ bytes =
                gcnew array<Byte>(length);

            Marshal::Copy(
                IntPtr(const_cast<unsigned char*>(text)),
                bytes,
                0,
                length
            );

            return Encoding::UTF8->GetString(bytes);
        }

        // =====================================================
        // BUKA DATABASE
        // =====================================================

        static bool OpenDatabase(sqlite3** database)
        {
            if (database == nullptr)
            {
                return false;
            }

            *database = nullptr;

            std::string path =
                ToUtf8(GetDatabasePath());

            int result = sqlite3_open(
                path.c_str(),
                database
            );

            if (result != SQLITE_OK)
            {
                if (*database != nullptr)
                {
                    sqlite3_close(*database);
                    *database = nullptr;
                }

                return false;
            }

            sqlite3_busy_timeout(
                *database,
                3000
            );

            return true;
        }

        // =====================================================
        // EKSEKUSI SQL TANPA HASIL
        // =====================================================

        static bool ExecuteSql(
            sqlite3* database,
            const char* sql
        )
        {
            if (database == nullptr || sql == nullptr)
            {
                return false;
            }

            char* errorMessage = nullptr;

            int result = sqlite3_exec(
                database,
                sql,
                nullptr,
                nullptr,
                &errorMessage
            );

            if (errorMessage != nullptr)
            {
                sqlite3_free(errorMessage);
            }

            return result == SQLITE_OK;
        }

        // =====================================================
        // AMBIL MAX ID
        // =====================================================

        static int GetMaxIdInternal(
            sqlite3* database
        )
        {
            if (database == nullptr)
            {
                return 0;
            }

            const char* sql =
                "SELECT COALESCE(MAX(ID), 0) FROM Pesanan;";

            sqlite3_stmt* statement = nullptr;

            int result = sqlite3_prepare_v2(
                database,
                sql,
                -1,
                &statement,
                nullptr
            );

            if (result != SQLITE_OK)
            {
                return 0;
            }

            int maxId = 0;

            if (sqlite3_step(statement) == SQLITE_ROW)
            {
                maxId = sqlite3_column_int(
                    statement,
                    0
                );
            }

            sqlite3_finalize(statement);

            return maxId;
        }

        // =====================================================
        // ISI DATA PESANAN DARI STATEMENT KE STACK
        // =====================================================

        static void PushRowToStack(
            sqlite3_stmt* statement,
            StackPesanan^ stack
        )
        {
            if (statement == nullptr || stack == nullptr)
            {
                return;
            }

            int id = sqlite3_column_int(
                statement,
                0
            );

            String^ namaPelanggan =
                FromUtf8(
                    sqlite3_column_text(statement, 1),
                    sqlite3_column_bytes(statement, 1)
                );

            String^ namaTugas =
                FromUtf8(
                    sqlite3_column_text(statement, 2),
                    sqlite3_column_bytes(statement, 2)
                );

            String^ jenisTugas =
                FromUtf8(
                    sqlite3_column_text(statement, 3),
                    sqlite3_column_bytes(statement, 3)
                );

            String^ deadline =
                FromUtf8(
                    sqlite3_column_text(statement, 4),
                    sqlite3_column_bytes(statement, 4)
                );

            double harga =
                sqlite3_column_double(
                    statement,
                    5
                );

            stack->pushDenganId(
                id,
                namaPelanggan,
                namaTugas,
                jenisTugas,
                deadline,
                harga
            );
        }

    public:

        // =====================================================
        // INITIALIZE DATABASE
        // =====================================================

        static bool InitializeDatabase()
        {
            sqlite3* database = nullptr;

            if (!OpenDatabase(&database))
            {
                return false;
            }

            const char* createTableSql =
                "CREATE TABLE IF NOT EXISTS Pesanan ("
                "ID INTEGER PRIMARY KEY,"
                "NamaPelanggan TEXT NOT NULL,"
                "NamaTugas TEXT NOT NULL,"
                "JenisTugas TEXT NOT NULL,"
                "Deadline TEXT NOT NULL,"
                "Harga REAL NOT NULL,"
                "Status TEXT NOT NULL DEFAULT 'Aktif',"
                "SelesaiPada TEXT NULL"
                ");";

            bool success = ExecuteSql(
                database,
                createTableSql
            );

            sqlite3_close(database);

            return success;
        }

        // =====================================================
        // SIMPAN PESANAN BARU
        // =====================================================

        static bool SimpanPesanan(Pesanan^ pesanan)
        {
            if (pesanan == nullptr)
            {
                return false;
            }

            sqlite3* database = nullptr;

            if (!OpenDatabase(&database))
            {
                return false;
            }

            const char* sql =
                "INSERT INTO Pesanan "
                "(ID, NamaPelanggan, NamaTugas, JenisTugas, Deadline, Harga, Status) "
                "VALUES (?, ?, ?, ?, ?, ?, 'Aktif');";

            sqlite3_stmt* statement = nullptr;

            int result = sqlite3_prepare_v2(
                database,
                sql,
                -1,
                &statement,
                nullptr
            );

            if (result != SQLITE_OK)
            {
                sqlite3_close(database);
                return false;
            }

            std::string pelanggan =
                ToUtf8(pesanan->namaPelanggan);

            std::string tugas =
                ToUtf8(pesanan->namaTugas);

            std::string jenis =
                ToUtf8(pesanan->jenisTugas);

            std::string deadline =
                ToUtf8(pesanan->deadline);

            sqlite3_bind_int(
                statement,
                1,
                pesanan->id
            );

            sqlite3_bind_text(
                statement,
                2,
                pelanggan.c_str(),
                static_cast<int>(pelanggan.size()),
                SQLITE_TRANSIENT
            );

            sqlite3_bind_text(
                statement,
                3,
                tugas.c_str(),
                static_cast<int>(tugas.size()),
                SQLITE_TRANSIENT
            );

            sqlite3_bind_text(
                statement,
                4,
                jenis.c_str(),
                static_cast<int>(jenis.size()),
                SQLITE_TRANSIENT
            );

            sqlite3_bind_text(
                statement,
                5,
                deadline.c_str(),
                static_cast<int>(deadline.size()),
                SQLITE_TRANSIENT
            );

            sqlite3_bind_double(
                statement,
                6,
                pesanan->harga
            );

            result = sqlite3_step(statement);

            sqlite3_finalize(statement);
            sqlite3_close(database);

            return result == SQLITE_DONE;
        }

        // =====================================================
        // TANDAI SELESAI
        // =====================================================

        static bool TandaiSelesai(int id)
        {
            sqlite3* database = nullptr;

            if (!OpenDatabase(&database))
            {
                return false;
            }

            const char* sql =
                "UPDATE Pesanan "
                "SET Status='Selesai', "
                "SelesaiPada=datetime('now','localtime') "
                "WHERE ID=? AND Status='Aktif';";

            sqlite3_stmt* statement = nullptr;

            int result = sqlite3_prepare_v2(
                database,
                sql,
                -1,
                &statement,
                nullptr
            );

            if (result != SQLITE_OK)
            {
                sqlite3_close(database);
                return false;
            }

            sqlite3_bind_int(
                statement,
                1,
                id
            );

            result = sqlite3_step(statement);

            int changedRows =
                sqlite3_changes(database);

            sqlite3_finalize(statement);
            sqlite3_close(database);

            return result == SQLITE_DONE &&
                changedRows > 0;
        }


        // =====================================================
        // HAPUS PESANAN AKTIF BERDASARKAN ID
        // =====================================================

        static bool HapusPesanan(int id)
        {
            sqlite3* database = nullptr;

            if (!OpenDatabase(&database))
            {
                return false;
            }

            const char* sql =
                "DELETE FROM Pesanan "
                "WHERE ID=? AND Status='Aktif';";

            sqlite3_stmt* statement = nullptr;

            int result = sqlite3_prepare_v2(
                database,
                sql,
                -1,
                &statement,
                nullptr
            );

            if (result != SQLITE_OK)
            {
                sqlite3_close(database);
                return false;
            }

            sqlite3_bind_int(
                statement,
                1,
                id
            );

            result = sqlite3_step(statement);

            int changedRows =
                sqlite3_changes(database);

            sqlite3_finalize(statement);
            sqlite3_close(database);

            return result == SQLITE_DONE &&
                changedRows > 0;
        }

        // =====================================================
        // LOAD PESANAN AKTIF KE STACK
        // =====================================================

        static bool LoadAktif(StackPesanan^ stack)
        {
            if (stack == nullptr)
            {
                return false;
            }

            sqlite3* database = nullptr;

            if (!OpenDatabase(&database))
            {
                return false;
            }

            const char* sql =
                "SELECT ID, NamaPelanggan, NamaTugas, "
                "JenisTugas, Deadline, Harga "
                "FROM Pesanan "
                "WHERE Status='Aktif' "
                "ORDER BY ID ASC;";

            sqlite3_stmt* statement = nullptr;

            int result = sqlite3_prepare_v2(
                database,
                sql,
                -1,
                &statement,
                nullptr
            );

            if (result != SQLITE_OK)
            {
                sqlite3_close(database);
                return false;
            }

            while (
                sqlite3_step(statement) == SQLITE_ROW
                )
            {
                PushRowToStack(
                    statement,
                    stack
                );
            }

            int nextId =
                GetMaxIdInternal(database) + 1;

            sqlite3_finalize(statement);
            sqlite3_close(database);

            stack->setNextId(nextId);

            return true;
        }

        // =====================================================
        // LOAD RIWAYAT KE STACK
        // =====================================================

        static bool LoadRiwayat(StackPesanan^ stack)
        {
            if (stack == nullptr)
            {
                return false;
            }

            sqlite3* database = nullptr;

            if (!OpenDatabase(&database))
            {
                return false;
            }

            const char* sql =
                "SELECT ID, NamaPelanggan, NamaTugas, "
                "JenisTugas, Deadline, Harga "
                "FROM Pesanan "
                "WHERE Status='Selesai' "
                "ORDER BY ID ASC;";

            sqlite3_stmt* statement = nullptr;

            int result = sqlite3_prepare_v2(
                database,
                sql,
                -1,
                &statement,
                nullptr
            );

            if (result != SQLITE_OK)
            {
                sqlite3_close(database);
                return false;
            }

            while (
                sqlite3_step(statement) == SQLITE_ROW
                )
            {
                PushRowToStack(
                    statement,
                    stack
                );
            }

            int nextId =
                GetMaxIdInternal(database) + 1;

            sqlite3_finalize(statement);
            sqlite3_close(database);

            stack->setNextId(nextId);

            return true;
        }

        // =====================================================
        // JUMLAH PESANAN SELESAI
        // =====================================================

        static int GetJumlahSelesai()
        {
            sqlite3* database = nullptr;

            if (!OpenDatabase(&database))
            {
                return 0;
            }

            const char* sql =
                "SELECT COUNT(*) FROM Pesanan "
                "WHERE Status='Selesai';";

            sqlite3_stmt* statement = nullptr;

            int result = sqlite3_prepare_v2(
                database,
                sql,
                -1,
                &statement,
                nullptr
            );

            if (result != SQLITE_OK)
            {
                sqlite3_close(database);
                return 0;
            }

            int jumlah = 0;

            if (sqlite3_step(statement) == SQLITE_ROW)
            {
                jumlah = sqlite3_column_int(
                    statement,
                    0
                );
            }

            sqlite3_finalize(statement);
            sqlite3_close(database);

            return jumlah;
        }

        // =====================================================
        // TOTAL PENDAPATAN
        // =====================================================

        static double GetTotalPendapatan()
        {
            sqlite3* database = nullptr;

            if (!OpenDatabase(&database))
            {
                return 0.0;
            }

            const char* sql =
                "SELECT COALESCE(SUM(Harga), 0) "
                "FROM Pesanan WHERE Status='Selesai';";

            sqlite3_stmt* statement = nullptr;

            int result = sqlite3_prepare_v2(
                database,
                sql,
                -1,
                &statement,
                nullptr
            );

            if (result != SQLITE_OK)
            {
                sqlite3_close(database);
                return 0.0;
            }

            double total = 0.0;

            if (sqlite3_step(statement) == SQLITE_ROW)
            {
                total = sqlite3_column_double(
                    statement,
                    0
                );
            }

            sqlite3_finalize(statement);
            sqlite3_close(database);

            return total;
        }

        // =====================================================
        // JUMLAH SEMUA DATA
        // =====================================================

        static int GetJumlahSemua()
        {
            sqlite3* database = nullptr;

            if (!OpenDatabase(&database))
            {
                return 0;
            }

            const char* sql =
                "SELECT COUNT(*) FROM Pesanan;";

            sqlite3_stmt* statement = nullptr;

            int result = sqlite3_prepare_v2(
                database,
                sql,
                -1,
                &statement,
                nullptr
            );

            if (result != SQLITE_OK)
            {
                sqlite3_close(database);
                return 0;
            }

            int jumlah = 0;

            if (sqlite3_step(statement) == SQLITE_ROW)
            {
                jumlah = sqlite3_column_int(
                    statement,
                    0
                );
            }

            sqlite3_finalize(statement);
            sqlite3_close(database);

            return jumlah;
        }
    };
}
